// ======================================================================
// \title  SimEnvironmentTestMain.cpp
// \author divyansh
// \brief  cpp file for SimEnvironment component test main function
// ======================================================================

#include "SimEnvironmentTester.hpp"

TEST(SimEnvironment, orbitAndEclipse) { MiniSatFdir::SimEnvironmentTester tester; tester.orbitAndEclipse(); }
TEST(SimEnvironment, phaseBounds) { MiniSatFdir::SimEnvironmentTester tester; tester.phaseBounds(); }

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
