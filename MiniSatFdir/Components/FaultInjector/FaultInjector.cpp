#include "MiniSatFdir/Components/FaultInjector/FaultInjector.hpp"
#include <algorithm>
#include <cmath>

namespace MiniSatFdir {
FaultInjector::FaultInjector(const char* const name) : FaultInjectorComponentBase(name) {}
void FaultInjector::publish() {
    const F64 drain = m_faults[0].active ? m_faults[0].magnitude : 0.0;
    const F64 solarFactor = m_faults[1].active ? 1.0 - m_faults[1].magnitude : 1.0;
    const F64 spike = m_faults[2].active ? m_faults[2].magnitude : 0.0;
    const F64 tumbleRate = m_faults[3].active ? m_faults[3].magnitude : 0.0;
    if (this->isConnected_powerFault_OutputPort(0))
        this->powerFault_out(0, drain, solarFactor);
    if (this->isConnected_thermalFault_OutputPort(0))
        this->thermalFault_out(0, spike);
    if (this->isConnected_attitudeFault_OutputPort(0))
        this->attitudeFault_out(0, m_faults[3].active, tumbleRate);
    U32 mask = 0;
    for (U32 i = 0; i < 4; ++i)
        if (m_faults[i].active)
            mask |= 1U << i;
    this->tlmWrite_InjectedFaultMask(mask);
}
void FaultInjector::INJECT_FAULT_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, U32 kind, F64 magnitude, U32 duration) {
    const bool valid = kind < 4 && std::isfinite(magnitude) && magnitude > 0.0 && (kind != 1 || magnitude <= 1.0);
    if (!valid) {
        this->log_WARNING_LO_InvalidFault(kind);
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::VALIDATION_ERROR);
        return;
    }
    m_faults[kind].active = true;
    m_faults[kind].magnitude = magnitude;
    m_faults[kind].remaining = duration;
    this->log_ACTIVITY_HI_FaultInjected(kind, magnitude, duration);
    publish();
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}
void FaultInjector::CLEAR_FAULT_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    for (U32 i = 0; i < 4; ++i) {
        if (m_faults[i].active)
            this->log_ACTIVITY_HI_FaultRemoved(i);
        m_faults[i].active = false;
    }
    publish();
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}
void FaultInjector::SET_BATTERY_SOC_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, F64 soc) {
    if (!std::isfinite(soc) || soc < 0.0 || soc > 100.0) {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::VALIDATION_ERROR);
        return;
    }
    if (this->isConnected_batteryOverride_OutputPort(0))
        this->batteryOverride_out(0, soc);
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}
void FaultInjector::tick_handler(FwIndexType, U32) {
    for (U32 i = 0; i < 4; ++i) {
        if (m_faults[i].active && m_faults[i].remaining > 0 && --m_faults[i].remaining == 0) {
            m_faults[i].active = false;
            this->log_ACTIVITY_HI_FaultRemoved(i);
        }
    }
    publish();
}
}  // namespace MiniSatFdir
