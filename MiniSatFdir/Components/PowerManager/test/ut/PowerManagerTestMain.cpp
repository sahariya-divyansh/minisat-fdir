// ======================================================================
// \title  PowerManagerTestMain.cpp
// \author divyansh
// \brief  cpp file for PowerManager component test main function
// ======================================================================

#include "PowerManagerTester.hpp"

TEST(PowerManager, chargeAndDischarge) { MiniSatFdir::PowerManagerTester tester; tester.chargeAndDischarge(); }
TEST(PowerManager, socBounds) { MiniSatFdir::PowerManagerTester tester; tester.socBounds(); }
TEST(PowerManager, invalidLoadAndEmptyBattery) { MiniSatFdir::PowerManagerTester tester; tester.invalidLoadAndEmptyBattery(); }
TEST(PowerManager, debounceAndShed) { MiniSatFdir::PowerManagerTester tester; tester.debounceAndShed(); }

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
