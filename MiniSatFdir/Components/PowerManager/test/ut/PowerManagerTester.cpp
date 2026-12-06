// ======================================================================
// \title  PowerManagerTester.cpp
// \author divyansh
// \brief  cpp file for PowerManager component test harness implementation class
// ======================================================================

#include "PowerManagerTester.hpp"

namespace MiniSatFdir {

  // ----------------------------------------------------------------------
  // Construction and destruction
  // ----------------------------------------------------------------------

  PowerManagerTester ::
    PowerManagerTester() :
      PowerManagerGTestBase("PowerManagerTester", PowerManagerTester::MAX_HISTORY_SIZE),
      component("PowerManager")
  {
    this->initComponents();
    this->connectPorts();
    this->component.loadParameters();
  }

  PowerManagerTester ::
    ~PowerManagerTester()
  {
    this->component.deinit();
  }

  // ----------------------------------------------------------------------
  // Tests
  // ----------------------------------------------------------------------

void PowerManagerTester::chargeAndDischarge() {
    invoke_to_illumination(0, false, 1.0); component.doDispatch();
    invoke_to_tick(0, 0); component.doDispatch();
    const F64 charged = tlmHistory_BatterySoC->at(0).arg;
    EXPECT_GT(charged, 80.0);
    invoke_to_illumination(0, true, 0.0); component.doDispatch();
    invoke_to_tick(0, 0); component.doDispatch();
    EXPECT_LT(tlmHistory_BatterySoC->at(1).arg, charged);
}
void PowerManagerTester::socBounds() {
    paramSet_InitialSoC(150.0, Fw::ParamValid::VALID);
    component.loadParameters();
    invoke_to_tick(0, 0); component.doDispatch();
    EXPECT_LE(tlmHistory_BatterySoC->at(0).arg, 100.0);
    EXPECT_GE(tlmHistory_BatterySoC->at(0).arg, 0.0);
}
void PowerManagerTester::invalidLoadAndEmptyBattery() {
    paramSet_InitialSoC(-20.0, Fw::ParamValid::VALID);
    component.loadParameters();
    sendCmd_SET_LOAD(0, 0, 99, true); component.doDispatch();
    invoke_to_tick(0, 0); component.doDispatch();
    EXPECT_DOUBLE_EQ(tlmHistory_BatterySoC->at(0).arg, 0.0);
    EXPECT_FALSE(tlmHistory_PayloadEnabled->at(0).arg);
    EXPECT_FALSE(tlmHistory_RadioEnabled->at(0).arg);
}
void PowerManagerTester::debounceAndShed() {
    paramSet_InitialSoC(9.0, Fw::ParamValid::VALID);
    component.loadParameters();
    for (U32 i = 0; i < 2; ++i) { invoke_to_tick(0, 0); component.doDispatch(); }
    ASSERT_EVENTS_BatteryLow_SIZE(0);
    ASSERT_EVENTS_BatteryCritical_SIZE(0);
    invoke_to_tick(0, 0); component.doDispatch();
    ASSERT_EVENTS_BatteryLow_SIZE(1);
    ASSERT_EVENTS_BatteryCritical_SIZE(1);
    invoke_to_tick(0, 0); component.doDispatch();
    ASSERT_EVENTS_BatteryLow_SIZE(1);
    sendCmd_SET_LOAD(0, 0, 0, true); component.doDispatch();
    invoke_to_tick(0, 0); component.doDispatch();
    EXPECT_TRUE(tlmHistory_PayloadEnabled->at(4).arg);
    invoke_to_shedLoads(0); component.doDispatch();
    invoke_to_tick(0, 0); component.doDispatch();
    EXPECT_FALSE(tlmHistory_PayloadEnabled->at(5).arg);
}

}
