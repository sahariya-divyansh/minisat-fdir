#ifndef MiniSatFdir_FaultInjector_HPP
#define MiniSatFdir_FaultInjector_HPP

#include "MiniSatFdir/Components/FaultInjector/FaultInjectorComponentAc.hpp"

namespace MiniSatFdir {
class FaultInjector final : public FaultInjectorComponentBase {
  public:
    explicit FaultInjector(const char* const name);
    ~FaultInjector() override = default;

  private:
    struct Fault {
        bool active = false;
        F64 magnitude = 0.0;
        U32 remaining = 0;
    };
    void tick_handler(FwIndexType portNum, U32 context) override;
    void INJECT_FAULT_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, U32 kind, F64 magnitude, U32 duration) override;
    void CLEAR_FAULT_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) override;
    void SET_BATTERY_SOC_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, F64 soc) override;
    void publish();
    Fault m_faults[4];
};
}  // namespace MiniSatFdir
#endif
