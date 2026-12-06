// ======================================================================
// \title  ModeManagerTestMain.cpp
// \author divyansh
// \brief  cpp file for ModeManager component test main function
// ======================================================================

#include "ModeManagerTester.hpp"

TEST(ModeManager, bootAndLow) { MiniSatFdir::ModeManagerTester tester; tester.bootAndLow(); }
TEST(ModeManager, criticalAndRecovery) { MiniSatFdir::ModeManagerTester tester; tester.criticalAndRecovery(); }
TEST(ModeManager, thermalFault) { MiniSatFdir::ModeManagerTester tester; tester.thermalFault(); }
TEST(ModeManager, rateFault) { MiniSatFdir::ModeManagerTester tester; tester.rateFault(); }
TEST(ModeManager, commandsAndReset) { MiniSatFdir::ModeManagerTester tester; tester.commandsAndReset(); }
TEST(ModeManager, transitionRowsAndClear) { MiniSatFdir::ModeManagerTester tester; tester.transitionRowsAndClear(); }
TEST(ModeManager, bootCritical) { MiniSatFdir::ModeManagerTester tester; tester.bootCritical(); }

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
