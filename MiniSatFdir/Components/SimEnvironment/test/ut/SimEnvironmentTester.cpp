// ======================================================================
// \title  SimEnvironmentTester.cpp
// \author divyansh
// \brief  cpp file for SimEnvironment component test harness implementation class
// ======================================================================

#include "SimEnvironmentTester.hpp"

namespace MiniSatFdir {

  // ----------------------------------------------------------------------
  // Construction and destruction
  // ----------------------------------------------------------------------

  SimEnvironmentTester ::
    SimEnvironmentTester() :
      SimEnvironmentGTestBase("SimEnvironmentTester", SimEnvironmentTester::MAX_HISTORY_SIZE),
      component("SimEnvironment")
  {
    this->initComponents();
    this->connectPorts();
    this->component.loadParameters();
  }

  SimEnvironmentTester ::
    ~SimEnvironmentTester()
  {
    this->component.deinit();
  }

  // ----------------------------------------------------------------------
  // Tests
  // ----------------------------------------------------------------------

void SimEnvironmentTester::orbitAndEclipse() {
    for (U32 i = 0; i < 66; ++i) { invoke_to_tick(0, 0); component.doDispatch(); }
    EXPECT_DOUBLE_EQ(tlmHistory_MissionElapsedTime->at(59).arg, 3600.0);
    EXPECT_FALSE(tlmHistory_InEclipse->at(58).arg);
    EXPECT_TRUE(tlmHistory_InEclipse->at(65).arg);
    ASSERT_EVENTS_EclipseEntry_SIZE(1);
}
void SimEnvironmentTester::phaseBounds() {
    for (U32 i = 0; i < 100; ++i) { invoke_to_tick(0, 0); component.doDispatch(); }
    ASSERT_EVENTS_EclipseEntry_SIZE(1);
    ASSERT_EVENTS_EclipseExit_SIZE(1);
    for (U32 i = 0; i < 100; ++i) {
        EXPECT_GE(tlmHistory_OrbitPhase->at(i).arg, 0.0);
        EXPECT_LT(tlmHistory_OrbitPhase->at(i).arg, 1.0);
    }
}
void SimEnvironmentTester::invalidConfig() {
    paramSet_OrbitPeriodSeconds(0.0, Fw::ParamValid::VALID);
    paramSet_EclipseFraction(2.0, Fw::ParamValid::VALID);
    paramSet_TimeAcceleration(-1.0, Fw::ParamValid::VALID);
    component.loadParameters();
    invoke_to_tick(0, 0); component.doDispatch();
    EXPECT_DOUBLE_EQ(tlmHistory_OrbitPhase->at(0).arg, 0.0);
    EXPECT_TRUE(tlmHistory_InEclipse->at(0).arg);
    EXPECT_DOUBLE_EQ(tlmHistory_MissionElapsedTime->at(0).arg, 0.0);
}

}
