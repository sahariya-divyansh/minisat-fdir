#include "MiniSatFdir/Components/SimEnvironment/SimEnvironment.hpp"
#include <algorithm>
#include <cmath>
namespace MiniSatFdir {
namespace {
F64 clampValue(F64 value, F64 low, F64 high) {
    return std::max(low, std::min(value, high));
}
}  // namespace
SimEnvironment::SimEnvironment(const char* const name) : SimEnvironmentComponentBase(name) {}
void SimEnvironment::tick_handler(FwIndexType, U32) {
    Fw::ParamValid valid;
    const F64 period = std::max(1.0, this->paramGet_OrbitPeriodSeconds(valid));
    const F64 fraction = clampValue(this->paramGet_EclipseFraction(valid), 0.0, 1.0);
    m_elapsed += std::max(0.0, this->paramGet_TimeAcceleration(valid));
    const F64 phase = std::fmod(m_elapsed, period) / period;
    const bool eclipse = phase >= 1.0 - fraction;
    const F64 daylight = 1.0 - fraction;
    const F64 sun = eclipse || daylight <= 0.0 ? 0.0 : std::sin(3.14159265358979323846 * phase / daylight);
    if (eclipse != m_eclipse) {
        if (eclipse)
            this->log_ACTIVITY_HI_EclipseEntry();
        else
            this->log_ACTIVITY_HI_EclipseExit();
        m_eclipse = eclipse;
    }
    for (FwIndexType i = 0; i < 2; ++i) {
        if (this->isConnected_illumination_OutputPort(i))
            this->illumination_out(i, eclipse, sun);
    }
    this->tlmWrite_OrbitPhase(phase);
    this->tlmWrite_InEclipse(eclipse);
    this->tlmWrite_MissionElapsedTime(m_elapsed);
}
}  // namespace MiniSatFdir
