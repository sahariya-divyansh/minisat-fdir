// ======================================================================
// \title  AttitudeSensorTester.cpp
// \author divyansh
// \brief  cpp file for AttitudeSensor component test harness implementation class
// ======================================================================

#include "AttitudeSensorTester.hpp"

namespace MiniSatFdir {

  // ----------------------------------------------------------------------
  // Construction and destruction
  // ----------------------------------------------------------------------

  AttitudeSensorTester ::
    AttitudeSensorTester() :
      AttitudeSensorGTestBase("AttitudeSensorTester", AttitudeSensorTester::MAX_HISTORY_SIZE),
      component("AttitudeSensor")
  {
    this->initComponents();
    this->connectPorts();
    this->component.loadParameters();
  }

  AttitudeSensorTester ::
    ~AttitudeSensorTester()
  {
    this->component.deinit();
  }

  // ----------------------------------------------------------------------
  // Tests
  // ----------------------------------------------------------------------

void AttitudeSensorTester::boundedNoise() {
    for (U32 i = 0; i < 20; ++i) { invoke_to_tick(0, 0); component.doDispatch(); }
    for (U32 i = 0; i < 20; ++i) {
        EXPECT_LE(std::abs(tlmHistory_GyroX->at(i).arg), 0.05);
        EXPECT_LE(std::abs(tlmHistory_GyroY->at(i).arg), 0.05);
        EXPECT_LE(std::abs(tlmHistory_GyroZ->at(i).arg), 0.05);
    }
}
void AttitudeSensorTester::deterministic() {
    invoke_to_tick(0, 0); component.doDispatch();
    EXPECT_NEAR(tlmHistory_GyroX->at(0).arg, -0.026354448, 0.00001);
}
void AttitudeSensorTester::tumblingFault() {
    sendCmd_SET_TUMBLING(0, 0, true); component.doDispatch();
    invoke_to_tick(0, 0); component.doDispatch();
    EXPECT_GT(tlmHistory_AngularRateMagnitude->at(0).arg, 5.0);
    ASSERT_EVENTS_HighAngularRate_SIZE(1);
}

}
