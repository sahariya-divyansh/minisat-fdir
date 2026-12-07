#include "MiniSatFdir/Components/ModeManager/ModeManager.hpp"
#include <algorithm>
#include <cmath>

namespace MiniSatFdir {
namespace {
U32 advance(U32 count, bool condition, U32 limit) {
    if (!condition)
        return 0;
    return count < limit ? count + 1 : limit;
}
}  // namespace
ModeManager::ModeManager(const char* const name) : ModeManagerComponentBase(name) {}
void ModeManager::powerState_handler(FwIndexType, F64 soc) {
    m_soc = soc;
    m_havePower = true;
}
void ModeManager::thermalState_handler(FwIndexType, F64 temp) {
    m_temp = temp;
    m_haveTemp = true;
}
void ModeManager::attitudeState_handler(FwIndexType, F64 rate) {
    m_rate = rate;
    m_haveRate = true;
}
void ModeManager::updateFault(U32 bit, bool active) {
    const bool wasActive = (m_faultMask & bit) != 0;
    if (active && !wasActive) {
        m_faultMask |= bit;
        ++m_faultCount;
        this->log_WARNING_HI_FaultDetected(bit);
    } else if (!active && wasActive) {
        m_faultMask &= ~bit;
        this->log_ACTIVITY_HI_FaultCleared(bit);
    }
}
bool ModeManager::recoveryReady() const {
    return m_faultMask == 0 && m_havePower;
}
void ModeManager::tick_handler(FwIndexType, U32) {
    Fw::ParamValid valid;
    const U32 n = std::max<U32>(1, this->paramGet_FaultSamples(valid));
    const U32 m = std::max<U32>(1, this->paramGet_RecoverySamples(valid));
    const bool low = m_havePower && std::isfinite(m_soc) && m_soc < this->paramGet_LowThreshold(valid);
    const bool critical = m_havePower && std::isfinite(m_soc) && m_soc < this->paramGet_CriticalThreshold(valid);
    const bool tempFault = m_haveTemp && (!std::isfinite(m_temp) || m_temp < this->paramGet_TempMin(valid) ||
                                          m_temp > this->paramGet_TempMax(valid));
    const bool rateFault = m_haveRate && (!std::isfinite(m_rate) || m_rate > this->paramGet_RateLimit(valid));
    m_lowCount = advance(m_lowCount, low, n);
    m_criticalCount = advance(m_criticalCount, critical, n);
    m_tempCount = advance(m_tempCount, tempFault, n);
    m_rateCount = advance(m_rateCount, rateFault, n);
    updateFault(1, m_lowCount >= n);
    updateFault(2, m_criticalCount >= n);
    updateFault(4, m_tempCount >= n);
    updateFault(8, m_rateCount >= n);
    const bool healthy = recoveryReady() && m_soc > this->paramGet_RecoveryThreshold(valid);
    m_recoveryCount = advance(m_recoveryCount, healthy, m);
    const bool firstTick = !m_started;
    if (firstTick)
        m_started = true;
    if (m_faultMask & (2 | 4 | 8)) {
        m_pendingReason = m_faultMask & (2 | 4 | 8);
        modeMachine_sendSignal_criticalFault();
    } else if (firstTick) {
        modeMachine_sendSignal_start();
    } else if (m_mode == Mode::NOMINAL && (m_faultMask & 1)) {
        m_pendingReason = 1;
        modeMachine_sendSignal_lowBattery();
    } else if ((m_mode == Mode::LOW_POWER || m_mode == Mode::SAFE) && m_recoveryCount >= m) {
        m_pendingReason = 0;
        modeMachine_sendSignal_recovered();
    }
    ++m_timeInMode;
    this->tlmWrite_CurrentMode(m_mode);
    this->tlmWrite_ActiveFaultMask(m_faultMask);
    this->tlmWrite_FaultCount(m_faultCount);
    this->tlmWrite_TimeInMode(m_timeInMode);
}
void ModeManager::enterMode(Mode next) {
    if (!m_started) {
        m_mode = next;
        return;
    }
    const Mode previous = m_mode;
    if (previous == next)
        return;
    m_mode = next;
    m_timeInMode = 0;
    m_recoveryCount = 0;
    this->log_ACTIVITY_HI_ModeChanged(previous, next, m_pendingReason);
    this->tlmWrite_CurrentMode(next);
    this->tlmWrite_TimeInMode(0);
}
void ModeManager::MiniSatFdir_ModeMachine_action_enteredBoot(SmId, MiniSatFdir_ModeMachine::Signal) {
    enterMode(Mode::BOOT);
    m_started = false;
}
void ModeManager::MiniSatFdir_ModeMachine_action_enteredNominal(SmId, MiniSatFdir_ModeMachine::Signal) {
    enterMode(Mode::NOMINAL);
    if (this->isConnected_setLoad_OutputPort(0)) {
        this->setLoad_out(0, 0, true);
        this->setLoad_out(0, 1, true);
    }
}
void ModeManager::MiniSatFdir_ModeMachine_action_enteredLow(SmId, MiniSatFdir_ModeMachine::Signal) {
    enterMode(Mode::LOW_POWER);
    if (this->isConnected_setLoad_OutputPort(0))
        this->setLoad_out(0, 0, false);
}
void ModeManager::MiniSatFdir_ModeMachine_action_enteredSafe(SmId, MiniSatFdir_ModeMachine::Signal) {
    enterMode(Mode::SAFE);
    if (this->isConnected_shedLoads_OutputPort(0))
        this->shedLoads_out(0);
}
void ModeManager::clearFaultState() {
    updateFault(1, false);
    updateFault(2, false);
    updateFault(4, false);
    updateFault(8, false);
    m_lowCount = m_criticalCount = m_tempCount = m_rateCount = m_recoveryCount = 0;
}
void ModeManager::SET_MODE_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, U32 target) {
    Fw::ParamValid valid;
    const bool healthy = recoveryReady() && m_soc > this->paramGet_RecoveryThreshold(valid);
    const bool validNominal = target == 1 && healthy && m_mode != Mode::NOMINAL && m_mode != Mode::BOOT;
    const bool validLow =
        target == 2 && m_mode != Mode::LOW_POWER && m_mode != Mode::BOOT && (m_faultMask & (2 | 4 | 8)) == 0;
    const bool validSafe = target == 3 && m_mode != Mode::SAFE;
    if (!(validNominal || validLow || validSafe)) {
        this->log_WARNING_LO_InvalidTransition(m_mode, target);
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::VALIDATION_ERROR);
        return;
    }
    m_pendingReason = 100;
    if (validNominal)
        modeMachine_sendSignal_forceNominal();
    if (validLow)
        modeMachine_sendSignal_forceLow();
    if (validSafe)
        modeMachine_sendSignal_forceSafe();
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}
void ModeManager::CLEAR_FAULTS_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    clearFaultState();
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}
void ModeManager::RESET_FDIR_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    clearFaultState();
    m_pendingReason = 101;
    modeMachine_sendSignal_reset();
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}
}  // namespace MiniSatFdir
