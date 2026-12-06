// ======================================================================
// \title  ThermalManagerTester.hpp
// \author divyansh
// \brief  hpp file for ThermalManager component test harness implementation class
// ======================================================================

#ifndef MiniSatFdir_ThermalManagerTester_HPP
#define MiniSatFdir_ThermalManagerTester_HPP

#include "MiniSatFdir/Components/ThermalManager/ThermalManagerGTestBase.hpp"
#include "MiniSatFdir/Components/ThermalManager/ThermalManager.hpp"

namespace MiniSatFdir {

  class ThermalManagerTester final :
    public ThermalManagerGTestBase
  {

    public:

      // ----------------------------------------------------------------------
      // Constants
      // ----------------------------------------------------------------------

      // Maximum size of histories storing events, telemetry, and port outputs
      static const FwSizeType MAX_HISTORY_SIZE = 256;

      // Instance ID supplied to the component instance under test
      static const FwEnumStoreType TEST_INSTANCE_ID = 0;

    public:

      // ----------------------------------------------------------------------
      // Construction and destruction
      // ----------------------------------------------------------------------

      //! Construct object ThermalManagerTester
      ThermalManagerTester();

      //! Destroy object ThermalManagerTester
      ~ThermalManagerTester();

    public:

      // ----------------------------------------------------------------------
      // Tests
      // ----------------------------------------------------------------------

      //! Behavioral tests
      void converges();
      void thresholds();
      void zeroTimeConstant();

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
      ThermalManager component;

  };

}

#endif
