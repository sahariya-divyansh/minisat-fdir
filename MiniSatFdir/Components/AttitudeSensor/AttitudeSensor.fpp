module MiniSatFdir {
    @ Simulated CubeSat AttitudeSensor
    active component AttitudeSensor {
        @ async input port tick interface
        async input port tick: Svc.Sched
        @ Inject a test tumbling rate
        async input port attitudeFault: AttitudeFault
        @ Report angular rate to the mode controller
        output port attitudeState: AttitudeState
        @ Ground control
        async command SET_TUMBLING(enabled: bool)
        @ Model configuration; units in the SDD
        param NoiseAmplitude: F64 default 0.05
        @ Model configuration; units in the SDD
        param NoiseSeed: U32 default 1
        @ Model configuration; units in the SDD
        param TumblingRate: F64 default 10.0
        @ Model configuration; units in the SDD
        param HighRateThreshold: F64 default 5.0
        @ Current model state
        telemetry GyroX: F64
        @ Current model state
        telemetry GyroY: F64
        @ Current model state
        telemetry GyroZ: F64
        @ Current model state
        telemetry AngularRateMagnitude: F64
        @ Threshold or state transition
        event HighAngularRate severity warning high format "High angular rate"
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
