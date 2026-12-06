// ======================================================================
// \title  ModeManagerTester.cpp
// \author divyansh
// \brief  cpp file for ModeManager component test harness implementation class
// ======================================================================

#include "ModeManagerTester.hpp"

namespace MiniSatFdir {

  // ----------------------------------------------------------------------
  // Construction and destruction
  // ----------------------------------------------------------------------

  ModeManagerTester ::
    ModeManagerTester() :
      ModeManagerGTestBase("ModeManagerTester", ModeManagerTester::MAX_HISTORY_SIZE),
      component("ModeManager")
  {
    this->initComponents();
    this->connectPorts();
    this->component.loadParameters();
  }

  ModeManagerTester ::
    ~ModeManagerTester()
  {
    this->component.deinit();
  }

  // ----------------------------------------------------------------------
  // Tests
  // ----------------------------------------------------------------------

void ModeManagerTester::sample(F64 soc, F64 temperature, F64 rate) {
    invoke_to_powerState(0, soc); component.dispatchAvailableMessages();
    invoke_to_thermalState(0, temperature); component.dispatchAvailableMessages();
    invoke_to_attitudeState(0, rate); component.dispatchAvailableMessages();
}
void ModeManagerTester::step() {
    invoke_to_tick(0, 0);
    component.dispatchAvailableMessages();
    component.dispatchAvailableMessages();
    component.dispatchAvailableMessages();
}
Mode ModeManagerTester::currentMode() const {
    return tlmHistory_CurrentMode->at(tlmHistory_CurrentMode->size() - 1).arg;
}
void ModeManagerTester::bootAndLow() {
    sample(80.0, 0.0, 0.0); step();
    EXPECT_EQ(currentMode(), Mode::NOMINAL);
    sample(20.0, 0.0, 0.0);
    step(); step(); EXPECT_EQ(currentMode(), Mode::NOMINAL);
    step(); EXPECT_EQ(currentMode(), Mode::LOW_POWER);
    ASSERT_EVENTS_FaultDetected_SIZE(1);
}
void ModeManagerTester::criticalAndRecovery() {
    sample(80.0, 0.0, 0.0); step();
    sample(5.0, 0.0, 0.0);
    step(); step(); EXPECT_EQ(currentMode(), Mode::NOMINAL);
    step(); EXPECT_EQ(currentMode(), Mode::SAFE);
    sample(40.0, 0.0, 0.0);
    for (U32 i = 0; i < 4; ++i) step();
    EXPECT_EQ(currentMode(), Mode::SAFE);
    step(); EXPECT_EQ(currentMode(), Mode::NOMINAL);
    ASSERT_EVENTS_FaultCleared_SIZE(2);
}
void ModeManagerTester::thermalFault() {
    sample(80.0, 0.0, 0.0); step();
    sample(80.0, 100.0, 0.0);
    step(); step(); EXPECT_EQ(currentMode(), Mode::NOMINAL);
    step(); EXPECT_EQ(currentMode(), Mode::SAFE);
}
void ModeManagerTester::rateFault() {
    sample(80.0, 0.0, 0.0); step();
    sample(80.0, 0.0, 10.0);
    step(); step(); EXPECT_EQ(currentMode(), Mode::NOMINAL);
    step(); EXPECT_EQ(currentMode(), Mode::SAFE);
}
void ModeManagerTester::commandsAndReset() {
    sample(80.0, 0.0, 0.0); step();
    sendCmd_SET_MODE(0, 0, 99); component.dispatchAvailableMessages();
    ASSERT_EVENTS_InvalidTransition_SIZE(1);
    sendCmd_SET_MODE(0, 1, 2); component.dispatchAvailableMessages(); component.dispatchAvailableMessages();
    EXPECT_EQ(currentMode(), Mode::LOW_POWER);
    sendCmd_SET_MODE(0, 2, 3); component.dispatchAvailableMessages(); component.dispatchAvailableMessages();
    EXPECT_EQ(currentMode(), Mode::SAFE);
    sendCmd_SET_MODE(0, 3, 1); component.dispatchAvailableMessages(); component.dispatchAvailableMessages();
    EXPECT_EQ(currentMode(), Mode::NOMINAL);
    sendCmd_RESET_FDIR(0, 4); component.dispatchAvailableMessages(); component.dispatchAvailableMessages();
    EXPECT_EQ(currentMode(), Mode::BOOT);
    step(); EXPECT_EQ(currentMode(), Mode::NOMINAL);
}
void ModeManagerTester::transitionRowsAndClear() {
    sample(80.0, 0.0, 0.0); step();
    sample(20.0, 0.0, 0.0);
    step(); step(); step(); EXPECT_EQ(currentMode(), Mode::LOW_POWER);
    sample(5.0, 0.0, 0.0);
    step(); step(); step(); EXPECT_EQ(currentMode(), Mode::SAFE);
    sample(80.0, 0.0, 0.0);
    sendCmd_CLEAR_FAULTS(0, 0); component.dispatchAvailableMessages();
    sendCmd_SET_MODE(0, 1, 2); component.dispatchAvailableMessages(); component.dispatchAvailableMessages();
    EXPECT_EQ(currentMode(), Mode::LOW_POWER);
    sendCmd_RESET_FDIR(0, 2); component.dispatchAvailableMessages(); component.dispatchAvailableMessages();
    EXPECT_EQ(currentMode(), Mode::BOOT);
    step(); EXPECT_EQ(currentMode(), Mode::NOMINAL);
    sendCmd_SET_MODE(0, 3, 3); component.dispatchAvailableMessages(); component.dispatchAvailableMessages();
    EXPECT_EQ(currentMode(), Mode::SAFE);
    sendCmd_RESET_FDIR(0, 4); component.dispatchAvailableMessages(); component.dispatchAvailableMessages();
    EXPECT_EQ(currentMode(), Mode::BOOT);
}
void ModeManagerTester::bootCritical() {
    paramSet_FaultSamples(1, Fw::ParamValid::VALID);
    component.loadParameters();
    sample(5.0, 0.0, 0.0); step();
    EXPECT_EQ(currentMode(), Mode::SAFE);
}

}
