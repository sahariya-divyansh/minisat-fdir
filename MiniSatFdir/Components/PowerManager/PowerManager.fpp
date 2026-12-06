module MiniSatFdir {
    @ Simulated CubeSat PowerManager
    active component PowerManager {
        @ async input port tick interface
        async input port tick: Svc.Sched
        @ async input port illumination interface
        async input port illumination: Illumination
        @ async input port shedLoads interface
        async input port shedLoads: ShedLoads
        @ Set one switchable load from the mode controller
        async input port setLoad: LoadControl
        @ Fault injection input for drain and solar degradation
        async input port powerFault: PowerFault
        @ Test-only battery state override
        async input port batteryOverride: BatteryStateOverride
        @ Publish electrical load for thermal heating
        output port heat: HeatInput
        @ Report battery state to the mode controller
        output port powerState: PowerState
        @ Ground control
        async command SET_LOAD(load: U32, enabled: bool)
        @ Model configuration; units in the SDD
        param TimeStepSeconds: F64 default 60.0
        @ Model configuration; units in the SDD
        param PanelMaxPower: F64 default 20.0
        @ Model configuration; units in the SDD
        param Capacity: F64 default 100.0
        @ Model configuration; units in the SDD
        param InitialSoC: F64 default 80.0
        @ Model configuration; units in the SDD
        param ChargeEfficiency: F64 default 0.9
        @ Model configuration; units in the SDD
        param DischargeEfficiency: F64 default 0.9
        @ Model configuration; units in the SDD
        param BaselineLoad: F64 default 5.0
        @ Model configuration; units in the SDD
        param PayloadLoad: F64 default 8.0
        @ Model configuration; units in the SDD
        param RadioLoad: F64 default 5.0
        @ Model configuration; units in the SDD
        param VoltageEmpty: F64 default 6.0
        @ Model configuration; units in the SDD
        param VoltageFull: F64 default 8.4
        @ Model configuration; units in the SDD
        param LowThreshold: F64 default 25.0
        @ Model configuration; units in the SDD
        param CriticalThreshold: F64 default 10.0
        @ Model configuration; units in the SDD
        param DebounceSamples: U32 default 3
        @ Current model state
        telemetry BatteryVoltage: F64
        @ Current model state
        telemetry BatterySoC: F64
        @ Current model state
        telemetry SolarPower: F64
        @ Current model state
        telemetry TotalLoad: F64
        @ Current model state
        telemetry PayloadEnabled: bool
        @ Current model state
        telemetry RadioEnabled: bool
        @ Threshold or state transition
        event BatteryLow severity warning low format "Battery low"
        @ Threshold or state transition
        event BatteryCritical severity warning high format "Battery critical"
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
