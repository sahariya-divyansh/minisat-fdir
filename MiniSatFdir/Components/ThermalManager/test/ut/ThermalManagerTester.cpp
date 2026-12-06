// ======================================================================
// \title  ThermalManagerTester.cpp
// \author divyansh
// \brief  cpp file for ThermalManager component test harness implementation class
// ======================================================================

#include "ThermalManagerTester.hpp"

namespace MiniSatFdir {

  // ----------------------------------------------------------------------
  // Construction and destruction
  // ----------------------------------------------------------------------

  ThermalManagerTester ::
    ThermalManagerTester() :
      ThermalManagerGTestBase("ThermalManagerTester", ThermalManagerTester::MAX_HISTORY_SIZE),
      component("ThermalManager")
  {
    this->initComponents();
    this->connectPorts();
    this->component.loadParameters();
  }

  ThermalManagerTester ::
    ~ThermalManagerTester()
  {
    this->component.deinit();
  }

  // ----------------------------------------------------------------------
  // Tests
  // ----------------------------------------------------------------------

void ThermalManagerTester::converges() {
    invoke_to_illumination(0, false, 1.0);
    for (U32 i = 0; i < 100; ++i) invoke_to_tick(0, 0);
    EXPECT_NEAR(tlmHistory_PanelTemp->at(99).arg, 40.0, 0.01);
    EXPECT_NEAR(tlmHistory_BatteryTemp->at(99).arg, -20.0, 0.01);
}
void ThermalManagerTester::thresholds() {
    invoke_to_heat(0, 200.0);
    for (U32 i = 0; i < 40; ++i) invoke_to_tick(0, 0);
    ASSERT_EVENTS_OverTemp_SIZE(1);
    invoke_to_heat(0, 0.0);
    for (U32 i = 0; i < 100; ++i) invoke_to_tick(0, 0);
    ASSERT_EVENTS_UnderTemp_SIZE(2);
    for (U32 i = 0; i < 10; ++i) invoke_to_tick(0, 0);
    ASSERT_EVENTS_UnderTemp_SIZE(2);
}
void ThermalManagerTester::zeroTimeConstant() {
    paramSet_PanelTau(0.0, Fw::ParamValid::VALID);
    component.loadParameters();
    invoke_to_illumination(0, false, 1.0);
    invoke_to_tick(0, 0);
    EXPECT_DOUBLE_EQ(tlmHistory_PanelTemp->at(0).arg, 40.0);
}

}
