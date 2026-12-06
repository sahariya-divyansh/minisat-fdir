module MiniSatFdir {
    @ Simulated CubeSat ThermalManager
    passive component ThermalManager {
        @ sync input port tick interface
        sync input port tick: Svc.Sched
        @ sync input port illumination interface
        sync input port illumination: Illumination
        @ sync input port heat interface
        sync input port heat: HeatInput
        @ Inject a test temperature spike
        sync input port thermalFault: ThermalFault
        @ Report battery temperature to the mode controller
        output port thermalState: ThermalState
        @ Model configuration; units in the SDD
        param TimeStepSeconds: F64 default 60.0
        @ Model configuration; units in the SDD
        param SpaceTemp: F64 default -20.0
        @ Model configuration; units in the SDD
        param BatteryTau: F64 default 600.0
        @ Model configuration; units in the SDD
        param PanelTau: F64 default 300.0
        @ Model configuration; units in the SDD
        param SunHeating: F64 default 60.0
        @ Model configuration; units in the SDD
        param LoadHeatingPerWatt: F64 default 0.5
        @ Model configuration; units in the SDD
        param OverTempThreshold: F64 default 50.0
        @ Model configuration; units in the SDD
        param UnderTempThreshold: F64 default -10.0
        @ Current model state
        telemetry BatteryTemp: F64
        @ Current model state
        telemetry PanelTemp: F64
        @ Threshold or state transition
        event OverTemp severity warning high format "Battery over temperature"
        @ Threshold or state transition
        event UnderTemp severity warning high format "Battery under temperature"
        @ Parameter command handling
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
