#ifndef MiniSatFdir_AttitudeSensor_HPP
#define MiniSatFdir_AttitudeSensor_HPP
#include "MiniSatFdir/Components/AttitudeSensor/AttitudeSensorComponentAc.hpp"
namespace MiniSatFdir {
class AttitudeSensor final : public AttitudeSensorComponentBase {
  public:
    explicit AttitudeSensor(const char* const compName);
    ~AttitudeSensor() override = default;

  private:
    void tick_handler(FwIndexType portNum, U32 context) override;
    void SET_TUMBLING_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, bool enabled) override;
    void attitudeFault_handler(FwIndexType portNum, bool tumbling, F64 rate) override;
    F64 nextNoise(F64 amplitude);
    bool m_initialized = false;
    bool m_tumbling = false;
    bool m_high = false;
    U32 m_state = 1;
    bool m_faultTumbling = false;
    F64 m_faultRate = 0.0;
};
}  // namespace MiniSatFdir
#endif
