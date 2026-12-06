module MiniSatFdir {
    @ Ground controlled test-only fault injection facility
    active component FaultInjector {
        @ Advance duration counters at 1 Hz
        async input port tick: Svc.Sched
        @ Inject battery drain and solar degradation
        output port powerFault: PowerFault
        @ Inject a thermal spike
        output port thermalFault: ThermalFault
        @ Inject gyro tumbling
        output port attitudeFault: AttitudeFault
        @ Set battery state for bounded integration demonstrations
        output port batteryOverride: BatteryStateOverride
        @ Inject fault type 0 drain, 1 solar, 2 thermal, 3 gyro
        async command INJECT_FAULT(kind: U32, magnitude: F64, duration: U32)
        @ Clear all injected faults
        async command CLEAR_FAULT
        @ Test-only battery state setter in percent
        async command SET_BATTERY_SOC(soc: F64)
        @ Active injected fault bits
        telemetry InjectedFaultMask: U32
        @ A test fault was injected
        event FaultInjected(kind: U32, magnitude: F64, duration: U32) severity activity high format "Injected fault {} magnitude {} duration {}"
        @ A test fault was cleared or expired
        event FaultRemoved(kind: U32) severity activity high format "Removed fault {}"
        @ Invalid fault injection request
        event InvalidFault(kind: U32) severity warning low format "Invalid fault {}"
        @ Command handling
        import Fw.Command
        @ Event handling
        import Fw.Event
        @ Telemetry handling
        import Fw.Channel
        @ Mission time
        time get port timeCaller
    }
}
