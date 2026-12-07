#ifndef MiniSatFdir_PowerManager_HPP
#define MiniSatFdir_PowerManager_HPP
#include "MiniSatFdir/Components/PowerManager/PowerManagerComponentAc.hpp"
namespace MiniSatFdir {
class PowerManager final : public PowerManagerComponentBase {
  public:
    explicit PowerManager(const char* const compName);
    ~PowerManager() override = default;

  private:
    void tick_handler(FwIndexType portNum, U32 context) override;
    void illumination_handler(FwIndexType portNum, bool inEclipse, F64 sunFactor) override;
    void shedLoads_handler(FwIndexType portNum) override;
    void setLoad_handler(FwIndexType portNum, U32 load, bool enabled) override;
    void powerFault_handler(FwIndexType portNum, F64 extraLoad, F64 solarFactor) override;
    void batteryOverride_handler(FwIndexType portNum, F64 soc) override;
    void SET_LOAD_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, U32 load, bool enabled) override;
    bool m_initialized = false;
    bool m_eclipse = false;
    bool m_payload = false;
    bool m_radio = false;
    bool m_lowActive = false;
    bool m_criticalActive = false;
    U32 m_lowCount = 0;
    U32 m_criticalCount = 0;
    F64 m_sun = 0.0;
    F64 m_soc = 0.0;
    F64 m_extraLoad = 0.0;
    F64 m_solarFactor = 1.0;
};
}  // namespace MiniSatFdir
#endif
