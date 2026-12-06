// ======================================================================
// \title  SimEnvironmentTester.hpp
// \author divyansh
// \brief  hpp file for SimEnvironment component test harness implementation class
// ======================================================================

#ifndef MiniSatFdir_SimEnvironmentTester_HPP
#define MiniSatFdir_SimEnvironmentTester_HPP

#include "MiniSatFdir/Components/SimEnvironment/SimEnvironmentGTestBase.hpp"
#include "MiniSatFdir/Components/SimEnvironment/SimEnvironment.hpp"

namespace MiniSatFdir {

  class SimEnvironmentTester final :
    public SimEnvironmentGTestBase
  {

    public:

      // ----------------------------------------------------------------------
      // Constants
      // ----------------------------------------------------------------------

      // Maximum size of histories storing events, telemetry, and port outputs
      static const FwSizeType MAX_HISTORY_SIZE = 256;

      // Instance ID supplied to the component instance under test
      static const FwEnumStoreType TEST_INSTANCE_ID = 0;

      // Queue depth supplied to the component instance under test
      static const FwSizeType TEST_INSTANCE_QUEUE_DEPTH = 10;

    public:

      // ----------------------------------------------------------------------
      // Construction and destruction
      // ----------------------------------------------------------------------

      //! Construct object SimEnvironmentTester
      SimEnvironmentTester();

      //! Destroy object SimEnvironmentTester
      ~SimEnvironmentTester();

    public:

      // ----------------------------------------------------------------------
      // Tests
      // ----------------------------------------------------------------------

      //! Behavioral tests
      void orbitAndEclipse();
      void phaseBounds();
      void invalidConfig();

    private:

      // ----------------------------------------------------------------------
      // Helper functions
      // ----------------------------------------------------------------------

      //! Connect ports
      void connectPorts();

      //! Initialize components
      void initComponents();

    private:

      // ----------------------------------------------------------------------
      // Member variables
      // ----------------------------------------------------------------------

      //! The component under test
      SimEnvironment component;

  };

}

#endif
