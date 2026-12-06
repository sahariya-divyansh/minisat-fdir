module MiniSatFdir {
    @ Simulated CubeSat SimEnvironment
    active component SimEnvironment {
        @ async input port tick interface
        async input port tick: Svc.Sched
        @ output port illumination interface
        output port illumination: [2] Illumination
        @ Model configuration; units in the SDD
        param OrbitPeriodSeconds: F64 default 5520.0
        @ Model configuration; units in the SDD
        param EclipseFraction: F64 default 0.35
        @ Model configuration; units in the SDD
        param TimeAcceleration: F64 default 60.0
        @ Current model state
        telemetry OrbitPhase: F64
        @ Current model state
        telemetry InEclipse: bool
        @ Current model state
        telemetry MissionElapsedTime: F64
        @ Threshold or state transition
        event EclipseEntry severity activity high format "Entered eclipse"
        @ Threshold or state transition
        event EclipseExit severity activity high format "Exited eclipse"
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
