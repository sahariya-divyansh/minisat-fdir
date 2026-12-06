// ======================================================================
// \title  AttitudeSensorTester.hpp
// \author divyansh
// \brief  hpp file for AttitudeSensor component test harness implementation class
// ======================================================================

#ifndef MiniSatFdir_AttitudeSensorTester_HPP
#define MiniSatFdir_AttitudeSensorTester_HPP

#include "MiniSatFdir/Components/AttitudeSensor/AttitudeSensorGTestBase.hpp"
#include "MiniSatFdir/Components/AttitudeSensor/AttitudeSensor.hpp"

namespace MiniSatFdir {

  class AttitudeSensorTester final :
    public AttitudeSensorGTestBase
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

      //! Construct object AttitudeSensorTester
      AttitudeSensorTester();

      //! Destroy object AttitudeSensorTester
      ~AttitudeSensorTester();

    public:

      // ----------------------------------------------------------------------
      // Tests
      // ----------------------------------------------------------------------

      //! Behavioral tests
      void boundedNoise();
      void deterministic();
      void tumblingFault();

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
      AttitudeSensor component;

  };

}

#endif
