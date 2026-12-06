// ======================================================================
// \title  PowerManagerTester.hpp
// \author divyansh
// \brief  hpp file for PowerManager component test harness implementation class
// ======================================================================

#ifndef MiniSatFdir_PowerManagerTester_HPP
#define MiniSatFdir_PowerManagerTester_HPP

#include "MiniSatFdir/Components/PowerManager/PowerManagerGTestBase.hpp"
#include "MiniSatFdir/Components/PowerManager/PowerManager.hpp"

namespace MiniSatFdir {

  class PowerManagerTester final :
    public PowerManagerGTestBase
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

      //! Construct object PowerManagerTester
      PowerManagerTester();

      //! Destroy object PowerManagerTester
      ~PowerManagerTester();

    public:

      // ----------------------------------------------------------------------
      // Tests
      // ----------------------------------------------------------------------

      //! Behavioral tests
      void chargeAndDischarge();
      void socBounds();
      void invalidLoadAndEmptyBattery();
      void debounceAndShed();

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
      PowerManager component;

  };

}

#endif
