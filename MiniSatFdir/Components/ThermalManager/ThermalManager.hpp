#ifndef MiniSatFdir_ThermalManager_HPP
#define MiniSatFdir_ThermalManager_HPP
#include "MiniSatFdir/Components/ThermalManager/ThermalManagerComponentAc.hpp"
namespace MiniSatFdir {
class ThermalManager final : public ThermalManagerComponentBase {
  public:
    explicit ThermalManager(const char* const compName);
    ~ThermalManager() override = default;

  private:
    void tick_handler(FwIndexType portNum, U32 context) override;
    void illumination_handler(FwIndexType portNum, bool inEclipse, F64 sunFactor) override;
    void heat_handler(FwIndexType portNum, F64 loadWatts) override;
    void thermalFault_handler(FwIndexType portNum, F64 spike) override;
    bool m_initialized = false;
    bool m_over = false;
    bool m_under = false;
    F64 m_battery = 0.0;
    F64 m_panel = 0.0;
    F64 m_sun = 0.0;
    F64 m_load = 0.0;
    F64 m_spike = 0.0;
};
}  // namespace MiniSatFdir
#endif
