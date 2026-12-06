module MiniSatFdir {
    @ Autonomous satellite operating mode machine
    state machine ModeMachine {
        initial enter BOOT
        signal start
        signal lowBattery
        signal criticalFault
        signal recovered
        signal forceNominal
        signal forceLow
        signal forceSafe
        signal reset
        action enteredBoot
        action enteredNominal
        action enteredLow
        action enteredSafe
        state BOOT {
            entry do { enteredBoot }
            on start enter NOMINAL
            on criticalFault enter SAFE
            on forceSafe enter SAFE
        }
        state NOMINAL {
            entry do { enteredNominal }
            on lowBattery enter LOW_POWER
            on criticalFault enter SAFE
            on forceLow enter LOW_POWER
            on forceSafe enter SAFE
            on reset enter BOOT
        }
        state LOW_POWER {
            entry do { enteredLow }
            on recovered enter NOMINAL
            on criticalFault enter SAFE
            on forceNominal enter NOMINAL
            on forceSafe enter SAFE
            on reset enter BOOT
        }
        state SAFE {
            entry do { enteredSafe }
            on recovered enter NOMINAL
            on forceNominal enter NOMINAL
            on forceLow enter LOW_POWER
            on reset enter BOOT
        }
    }
}
