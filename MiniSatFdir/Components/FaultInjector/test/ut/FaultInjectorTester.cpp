// ======================================================================
// \title  FaultInjectorTester.cpp
// \author divyansh
// \brief  cpp file for FaultInjector component test harness implementation class
// ======================================================================

#include "FaultInjectorTester.hpp"

namespace MiniSatFdir {

  // ----------------------------------------------------------------------
  // Construction and destruction
  // ----------------------------------------------------------------------

  FaultInjectorTester ::
    FaultInjectorTester() :
      FaultInjectorGTestBase("FaultInjectorTester", FaultInjectorTester::MAX_HISTORY_SIZE),
      component("FaultInjector")
  {
    this->initComponents();
    this->connectPorts();
  }

  FaultInjectorTester ::
    ~FaultInjectorTester()
  {
    this->component.deinit();
  }

  // ----------------------------------------------------------------------
  // Tests
  // ----------------------------------------------------------------------

void FaultInjectorTester::injectAndExpire() {
    sendCmd_INJECT_FAULT(0, 0, 0, 100.0, 2); component.doDispatch();
    ASSERT_EVENTS_FaultInjected_SIZE(1);
    ASSERT_TLM_InjectedFaultMask(tlmHistory_InjectedFaultMask->size() - 1, 1);
    invoke_to_tick(0, 0); component.doDispatch();
    ASSERT_EVENTS_FaultRemoved_SIZE(0);
    invoke_to_tick(0, 0); component.doDispatch();
    ASSERT_EVENTS_FaultRemoved_SIZE(1);
    ASSERT_TLM_InjectedFaultMask(tlmHistory_InjectedFaultMask->size() - 1, 0);
}
void FaultInjectorTester::clearAndReject() {
    sendCmd_SET_BATTERY_SOC(0, 0, 40.0); component.doDispatch();
    sendCmd_SET_BATTERY_SOC(0, 1, 140.0); component.doDispatch();
    sendCmd_INJECT_FAULT(0, 2, 1, 0.5, 0); component.doDispatch();
    sendCmd_INJECT_FAULT(0, 3, 2, 1000.0, 0); component.doDispatch();
    sendCmd_INJECT_FAULT(0, 4, 3, 10.0, 0); component.doDispatch();
    ASSERT_TLM_InjectedFaultMask(tlmHistory_InjectedFaultMask->size() - 1, 14);
    sendCmd_INJECT_FAULT(0, 5, 99, 1.0, 0); component.doDispatch();
    ASSERT_EVENTS_InvalidFault_SIZE(1);
    sendCmd_CLEAR_FAULT(0, 6); component.doDispatch();
    ASSERT_TLM_InjectedFaultMask(tlmHistory_InjectedFaultMask->size() - 1, 0);
    ASSERT_EVENTS_FaultRemoved_SIZE(3);
}

}
