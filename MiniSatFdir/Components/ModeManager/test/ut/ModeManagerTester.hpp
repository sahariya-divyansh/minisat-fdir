// ======================================================================
// \title  ModeManagerTester.hpp
// \author divyansh
// \brief  hpp file for ModeManager component test harness implementation class
// ======================================================================

#ifndef MiniSatFdir_ModeManagerTester_HPP
#define MiniSatFdir_ModeManagerTester_HPP

#include "MiniSatFdir/Components/ModeManager/ModeManagerGTestBase.hpp"
#include "MiniSatFdir/Components/ModeManager/ModeManager.hpp"

namespace MiniSatFdir {

  class TestableModeManager : public ModeManager {
    public:
      using ModeManager::ModeManager;
      using ModeManager::dispatchAvailableMessages;
  };

  class ModeManagerTester final :
    public ModeManagerGTestBase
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
      static const FwSizeType TEST_INSTANCE_QUEUE_DEPTH = 64;

    public:

      // ----------------------------------------------------------------------
      // Construction and destruction
      // ----------------------------------------------------------------------

      //! Construct object ModeManagerTester
      ModeManagerTester();

      //! Destroy object ModeManagerTester
      ~ModeManagerTester();

    public:

      // ----------------------------------------------------------------------
      // Tests
      // ----------------------------------------------------------------------

      void bootAndLow();
      void criticalAndRecovery();
      void thermalFault();
      void rateFault();
      void commandsAndReset();
      void transitionRowsAndClear();
      void bootCritical();

    private:

      // ----------------------------------------------------------------------
      // Helper functions
      // ----------------------------------------------------------------------

      //! Connect ports
      void connectPorts();

      //! Initialize components
      void initComponents();
      void sample(F64 soc, F64 temperature, F64 rate);
      void step();
      Mode currentMode() const;

    private:

      // ----------------------------------------------------------------------
      // Member variables
      // ----------------------------------------------------------------------

      //! The component under test
      TestableModeManager component;

  };

}

#endif
