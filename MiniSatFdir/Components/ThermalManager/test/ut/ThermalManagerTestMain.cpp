// ======================================================================
// \title  ThermalManagerTestMain.cpp
// \author divyansh
// \brief  cpp file for ThermalManager component test main function
// ======================================================================

#include "ThermalManagerTester.hpp"

TEST(ThermalManager, converges) { MiniSatFdir::ThermalManagerTester tester; tester.converges(); }
TEST(ThermalManager, thresholds) { MiniSatFdir::ThermalManagerTester tester; tester.thresholds(); }

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
