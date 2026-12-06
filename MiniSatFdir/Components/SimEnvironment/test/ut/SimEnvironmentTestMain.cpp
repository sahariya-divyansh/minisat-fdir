// ======================================================================
// \title  SimEnvironmentTestMain.cpp
// \author divyansh
// \brief  cpp file for SimEnvironment component test main function
// ======================================================================

#include "SimEnvironmentTester.hpp"

TEST(SimEnvironment, orbitAndEclipse) { MiniSatFdir::SimEnvironmentTester tester; tester.orbitAndEclipse(); }
TEST(SimEnvironment, phaseBounds) { MiniSatFdir::SimEnvironmentTester tester; tester.phaseBounds(); }
TEST(SimEnvironment, invalidConfig) { MiniSatFdir::SimEnvironmentTester tester; tester.invalidConfig(); }

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
