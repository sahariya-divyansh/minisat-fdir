#include "MiniSatFdir/Components/ThermalManager/ThermalManager.hpp"
#include <algorithm>
#include <cmath>
namespace MiniSatFdir {
namespace {
F64 clampValue(F64 value, F64 low, F64 high) {
    return std::max(low, std::min(value, high));
}
}  // namespace
ThermalManager::ThermalManager(const char* const name) : ThermalManagerComponentBase(name) {}
void ThermalManager::illumination_handler(FwIndexType, bool eclipse, F64 sun) {
    m_sun = eclipse ? 0.0 : clampValue(sun, 0.0, 1.0);
}
void ThermalManager::heat_handler(FwIndexType, F64 load) {
    m_load = std::max(0.0, load);
}
void ThermalManager::thermalFault_handler(FwIndexType, F64 spike) {
    m_spike = spike;
}
void ThermalManager::tick_handler(FwIndexType, U32) {
    Fw::ParamValid valid;
    const F64 space = this->paramGet_SpaceTemp(valid);
    if (!m_initialized) {
        m_battery = space;
        m_panel = space;
        m_initialized = true;
    }
    const F64 dt = std::max(0.0, this->paramGet_TimeStepSeconds(valid));
    const F64 panelTarget = space + m_sun * this->paramGet_SunHeating(valid);
    const F64 batteryTarget = space + m_load * this->paramGet_LoadHeatingPerWatt(valid) + m_spike;
    const F64 panelTau = std::max(0.001, this->paramGet_PanelTau(valid));
    const F64 batteryTau = std::max(0.001, this->paramGet_BatteryTau(valid));
    m_panel += (panelTarget - m_panel) * (1.0 - std::exp(-dt / panelTau));
    m_battery += (batteryTarget - m_battery) * (1.0 - std::exp(-dt / batteryTau));
    const bool over = m_battery >= this->paramGet_OverTempThreshold(valid);
    const bool under = m_battery <= this->paramGet_UnderTempThreshold(valid);
    if (over && !m_over)
        this->log_WARNING_HI_OverTemp();
    if (under && !m_under)
        this->log_WARNING_HI_UnderTemp();
    m_over = over;
    m_under = under;
    this->tlmWrite_BatteryTemp(m_battery);
    this->tlmWrite_PanelTemp(m_panel);
    if (this->isConnected_thermalState_OutputPort(0))
        this->thermalState_out(0, m_battery);
}
}  // namespace MiniSatFdir
