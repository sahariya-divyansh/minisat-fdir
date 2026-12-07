#include "MiniSatFdir/Components/AttitudeSensor/AttitudeSensor.hpp"
#include <algorithm>
#include <cmath>
namespace MiniSatFdir {
AttitudeSensor::AttitudeSensor(const char* const name) : AttitudeSensorComponentBase(name) {}
void AttitudeSensor::attitudeFault_handler(FwIndexType, bool tumbling, F64 rate) {
    m_faultTumbling = tumbling;
    m_faultRate = std::max(0.0, rate);
}
void AttitudeSensor::SET_TUMBLING_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, bool enabled) {
    m_tumbling = enabled;
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}
F64 AttitudeSensor::nextNoise(F64 amplitude) {
    m_state = 1664525U * m_state + 1013904223U;
    return (static_cast<F64>(m_state) / 4294967295.0 * 2.0 - 1.0) * amplitude;
}
void AttitudeSensor::tick_handler(FwIndexType, U32) {
    Fw::ParamValid valid;
    if (!m_initialized) {
        m_state = this->paramGet_NoiseSeed(valid);
        m_initialized = true;
    }
    const F64 noise = std::max(0.0, this->paramGet_NoiseAmplitude(valid));
    const F64 tumble = m_faultTumbling ? m_faultRate : (m_tumbling ? this->paramGet_TumblingRate(valid) : 0.0);
    const F64 x = tumble + nextNoise(noise);
    const F64 y = nextNoise(noise);
    const F64 z = nextNoise(noise);
    const F64 magnitude = std::sqrt(x * x + y * y + z * z);
    const bool high = magnitude >= this->paramGet_HighRateThreshold(valid);
    if (high && !m_high)
        this->log_WARNING_HI_HighAngularRate();
    m_high = high;
    this->tlmWrite_GyroX(x);
    this->tlmWrite_GyroY(y);
    this->tlmWrite_GyroZ(z);
    this->tlmWrite_AngularRateMagnitude(magnitude);
    if (this->isConnected_attitudeState_OutputPort(0))
        this->attitudeState_out(0, magnitude);
}
}  // namespace MiniSatFdir
