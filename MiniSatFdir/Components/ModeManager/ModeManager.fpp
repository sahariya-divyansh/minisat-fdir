module MiniSatFdir {
    @ Satellite operating modes
    enum Mode: U32 { BOOT = 0, NOMINAL = 1, LOW_POWER = 2, SAFE = 3 }
    @ Autonomous fault detection, isolation, and recovery controller
    active component ModeManager {
        state machine instance modeMachine: ModeMachine
        @ Evaluate current fault samples at 1 Hz
        async input port tick: Svc.Sched
        @ Receive battery state of charge
        async input port powerState: PowerState
        @ Receive battery temperature
        async input port thermalState: ThermalState
        @ Receive angular rate
        async input port attitudeState: AttitudeState
        @ Change one nonessential load
        output port setLoad: LoadControl
        @ Shed all nonessential loads
        output port shedLoads: ShedLoads
        @ Ground mode request using numeric value for explicit validation
        async command SET_MODE(mode: U32)
        @ Clear latched fault counters and re-evaluate sensors
        async command CLEAR_FAULTS
        @ Reset controller to BOOT
        async command RESET_FDIR
        @ Low battery threshold in percent
        param LowThreshold: F64 default 25.0
        @ Critical battery threshold in percent
        param CriticalThreshold: F64 default 10.0
        @ Recovery battery threshold in percent
        param RecoveryThreshold: F64 default 35.0
        @ Consecutive samples to trigger a fault
        param FaultSamples: U32 default 3
        @ Consecutive healthy samples to recover
        param RecoverySamples: U32 default 5
        @ Battery lower safe temperature in Celsius
        param TempMin: F64 default -30.0
        @ Battery upper safe temperature in Celsius
        param TempMax: F64 default 50.0
        @ Maximum allowed angular rate in degrees per second
        param RateLimit: F64 default 5.0
        @ Current operating mode
        telemetry CurrentMode: Mode
        @ Bit mask of active fault detections
        telemetry ActiveFaultMask: U32
        @ Number of detected fault episodes
        telemetry FaultCount: U32
        @ Wall seconds since the last mode transition
        telemetry TimeInMode: U32
        @ Mode transition with reason code
        event ModeChanged(from: Mode, to: Mode, reason: U32) severity activity high format "Mode {} to {} reason {}"
        @ Fault bit became active
        event FaultDetected(faultId: U32) severity warning high format "Fault detected {}"
        @ Fault bit cleared
        event FaultCleared(faultId: U32) severity activity high format "Fault cleared {}"
        @ Ground mode request rejected
        event InvalidTransition(from: Mode, to: U32) severity warning low format "Invalid mode transition from {} to {}"
        @ Command handling
        import Fw.Command
        @ Event handling
        import Fw.Event
        @ Telemetry handling
        import Fw.Channel
        @ Mission time
        time get port timeCaller
        @ Parameter lookup
        param get port prmGetOut
        @ Parameter update
        param set port prmSetOut
    }
}
