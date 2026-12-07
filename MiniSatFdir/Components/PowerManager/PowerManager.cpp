#include "MiniSatFdir/Components/PowerManager/PowerManager.hpp"
#include <algorithm>
namespace MiniSatFdir {
namespace {
F64 clampValue(F64 value, F64 low, F64 high) {
    return std::max(low, std::min(value, high));
}
}  // namespace
PowerManager::PowerManager(const char* const name) : PowerManagerComponentBase(name) {}
void PowerManager::illumination_handler(FwIndexType, bool eclipse, F64 sun) {
    m_eclipse = eclipse;
    m_sun = clampValue(sun, 0.0, 1.0);
}
void PowerManager::shedLoads_handler(FwIndexType) {
    m_payload = false;
    m_radio = false;
}
void PowerManager::setLoad_handler(FwIndexType, U32 load, bool enabled) {
    if (load == 0)
        m_payload = enabled;
    if (load == 1)
        m_radio = enabled;
}
void PowerManager::powerFault_handler(FwIndexType, F64 extraLoad, F64 solarFactor) {
    m_extraLoad = std::max(0.0, extraLoad);
    m_solarFactor = clampValue(solarFactor, 0.0, 1.0);
}
void PowerManager::batteryOverride_handler(FwIndexType, F64 soc) {
    m_soc = clampValue(soc, 0.0, 100.0);
    m_initialized = true;
}
void PowerManager::SET_LOAD_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, U32 load, bool enabled) {
    if (load == 0)
        m_payload = enabled;
    else if (load == 1)
        m_radio = enabled;
    else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::VALIDATION_ERROR);
        return;
    }
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}
void PowerManager::tick_handler(FwIndexType, U32) {
    Fw::ParamValid valid;
    if (!m_initialized) {
        m_soc = clampValue(this->paramGet_InitialSoC(valid), 0.0, 100.0);
        m_initialized = true;
    }
    const F64 capacity = std::max(0.001, this->paramGet_Capacity(valid));
    const F64 solar = m_eclipse ? 0.0 : std::max(0.0, this->paramGet_PanelMaxPower(valid)) * m_sun * m_solarFactor;
    const F64 load = std::max(0.0, this->paramGet_BaselineLoad(valid)) +
                     (m_payload ? std::max(0.0, this->paramGet_PayloadLoad(valid)) : 0.0) +
                     (m_radio ? std::max(0.0, this->paramGet_RadioLoad(valid)) : 0.0) + m_extraLoad;
    // The injected drain represents an external electrical fault, not heat inside the battery.
    if (this->isConnected_heat_OutputPort(0))
        this->heat_out(0, load - m_extraLoad);
    const F64 net = solar - load;
    const F64 efficiency = net >= 0.0 ? clampValue(this->paramGet_ChargeEfficiency(valid), 0.0, 1.0)
                                      : 1.0 / std::max(0.001, this->paramGet_DischargeEfficiency(valid));
    const F64 dtHours = std::max(0.0, this->paramGet_TimeStepSeconds(valid)) / 3600.0;
    m_soc = clampValue(m_soc + net * efficiency * dtHours / capacity * 100.0, 0.0, 100.0);
    const F64 voltage = this->paramGet_VoltageEmpty(valid) +
                        (this->paramGet_VoltageFull(valid) - this->paramGet_VoltageEmpty(valid)) * m_soc / 100.0;
    const U32 debounce = std::max<U32>(1, this->paramGet_DebounceSamples(valid));
    const bool low = m_soc <= this->paramGet_LowThreshold(valid);
    const bool critical = m_soc <= this->paramGet_CriticalThreshold(valid);
    m_lowCount = low ? std::min(debounce, m_lowCount + 1) : 0;
    m_criticalCount = critical ? std::min(debounce, m_criticalCount + 1) : 0;
    if (!low)
        m_lowActive = false;
    if (!critical)
        m_criticalActive = false;
    if (m_lowCount >= debounce && !m_lowActive) {
        this->log_WARNING_LO_BatteryLow();
        m_lowActive = true;
    }
    if (m_criticalCount >= debounce && !m_criticalActive) {
        this->log_WARNING_HI_BatteryCritical();
        m_criticalActive = true;
    }
    this->tlmWrite_BatteryVoltage(voltage);
    this->tlmWrite_BatterySoC(m_soc);
    this->tlmWrite_SolarPower(solar);
    this->tlmWrite_TotalLoad(load);
    this->tlmWrite_PayloadEnabled(m_payload);
    this->tlmWrite_RadioEnabled(m_radio);
    if (this->isConnected_powerState_OutputPort(0))
        this->powerState_out(0, m_soc);
}
}  // namespace MiniSatFdir
