#ifndef MiniSatFdir_SimEnvironment_HPP
#define MiniSatFdir_SimEnvironment_HPP
#include "MiniSatFdir/Components/SimEnvironment/SimEnvironmentComponentAc.hpp"
namespace MiniSatFdir {
class SimEnvironment final : public SimEnvironmentComponentBase {
  public:
    explicit SimEnvironment(const char* const compName);
    ~SimEnvironment() override = default;

  private:
    void tick_handler(FwIndexType portNum, U32 context) override;
    F64 m_elapsed = 0.0;
    bool m_eclipse = false;
};
}  // namespace MiniSatFdir
#endif
