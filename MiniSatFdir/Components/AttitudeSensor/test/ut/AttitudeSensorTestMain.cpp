// ======================================================================
// \title  AttitudeSensorTestMain.cpp
// \author divyansh
// \brief  cpp file for AttitudeSensor component test main function
// ======================================================================

#include "AttitudeSensorTester.hpp"

TEST(AttitudeSensor, boundedNoise) { MiniSatFdir::AttitudeSensorTester tester; tester.boundedNoise(); }
TEST(AttitudeSensor, deterministic) { MiniSatFdir::AttitudeSensorTester tester; tester.deterministic(); }
TEST(AttitudeSensor, tumblingFault) { MiniSatFdir::AttitudeSensorTester tester; tester.tumblingFault(); }

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
