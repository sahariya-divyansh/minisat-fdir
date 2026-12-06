// ======================================================================
// \title  FaultInjectorTester.hpp
// \author divyansh
// \brief  hpp file for FaultInjector component test harness implementation class
// ======================================================================

#ifndef MiniSatFdir_FaultInjectorTester_HPP
#define MiniSatFdir_FaultInjectorTester_HPP

#include "MiniSatFdir/Components/FaultInjector/FaultInjectorGTestBase.hpp"
#include "MiniSatFdir/Components/FaultInjector/FaultInjector.hpp"

namespace MiniSatFdir {

  class FaultInjectorTester final :
    public FaultInjectorGTestBase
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

      //! Construct object FaultInjectorTester
      FaultInjectorTester();

      //! Destroy object FaultInjectorTester
      ~FaultInjectorTester();

    public:

      // ----------------------------------------------------------------------
      // Tests
      // ----------------------------------------------------------------------

      void injectAndExpire();
      void clearAndReject();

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
      FaultInjector component;

  };

}

#endif
