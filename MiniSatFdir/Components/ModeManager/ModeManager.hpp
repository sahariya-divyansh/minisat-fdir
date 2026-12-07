#ifndef MiniSatFdir_ModeManager_HPP
#define MiniSatFdir_ModeManager_HPP

#include "MiniSatFdir/Components/ModeManager/ModeManagerComponentAc.hpp"

namespace MiniSatFdir {
class ModeManager : public ModeManagerComponentBase {
  public:
    explicit ModeManager(const char* const name);
    ~ModeManager() override = default;

  private:
    void tick_handler(FwIndexType portNum, U32 context) override;
    void powerState_handler(FwIndexType portNum, F64 soc) override;
    void thermalState_handler(FwIndexType portNum, F64 batteryTemp) override;
    void attitudeState_handler(FwIndexType portNum, F64 rate) override;
    void SET_MODE_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, U32 mode) override;
    void CLEAR_FAULTS_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) override;
    void RESET_FDIR_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) override;
    void MiniSatFdir_ModeMachine_action_enteredBoot(SmId smId, MiniSatFdir_ModeMachine::Signal signal) override;
    void MiniSatFdir_ModeMachine_action_enteredNominal(SmId smId, MiniSatFdir_ModeMachine::Signal signal) override;
    void MiniSatFdir_ModeMachine_action_enteredLow(SmId smId, MiniSatFdir_ModeMachine::Signal signal) override;
    void MiniSatFdir_ModeMachine_action_enteredSafe(SmId smId, MiniSatFdir_ModeMachine::Signal signal) override;
    void updateFault(U32 bit, bool active);
    void enterMode(Mode next);
    void clearFaultState();
    bool recoveryReady() const;

    Mode m_mode = Mode::BOOT;
    U32 m_pendingReason = 0;
    U32 m_faultMask = 0;
    U32 m_faultCount = 0;
    U32 m_timeInMode = 0;
    U32 m_lowCount = 0;
    U32 m_criticalCount = 0;
    U32 m_tempCount = 0;
    U32 m_rateCount = 0;
    U32 m_recoveryCount = 0;
    F64 m_soc = 100.0;
    F64 m_temp = 0.0;
    F64 m_rate = 0.0;
    bool m_havePower = false;
    bool m_haveTemp = false;
    bool m_haveRate = false;
    bool m_started = false;
};
}  // namespace MiniSatFdir
#endif
