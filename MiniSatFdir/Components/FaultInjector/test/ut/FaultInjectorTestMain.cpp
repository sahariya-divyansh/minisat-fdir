// ======================================================================
// \title  FaultInjectorTestMain.cpp
// \author divyansh
// \brief  cpp file for FaultInjector component test main function
// ======================================================================

#include "FaultInjectorTester.hpp"

TEST(FaultInjector, injectAndExpire) { MiniSatFdir::FaultInjectorTester tester; tester.injectAndExpire(); }
TEST(FaultInjector, clearAndReject) { MiniSatFdir::FaultInjectorTester tester; tester.clearAndReject(); }

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
