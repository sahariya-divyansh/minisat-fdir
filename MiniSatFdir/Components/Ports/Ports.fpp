module MiniSatFdir {
    @ Eclipse state and effective panel illumination
    port Illumination(inEclipse: bool, sunFactor: F64)
    @ Request that nonessential loads be disabled
    port ShedLoads()
    @ Electrical load available for thermal heating
    port HeatInput(loadWatts: F64)
    @ Battery state of charge for autonomous mode decisions
    port PowerState(soc: F64)
    @ Battery temperature for autonomous mode decisions
    port ThermalState(batteryTemp: F64)
    @ Angular rate for autonomous mode decisions
    port AttitudeState(rate: F64)
    @ Control one switchable load, zero payload and one radio
    port LoadControl(load: U32, enabled: bool)
    @ Inject battery drain and solar panel degradation
    port PowerFault(extraLoad: F64, solarFactor: F64)
    @ Inject a battery temperature spike
    port ThermalFault(spike: F64)
    @ Inject a gyro tumbling rate
    port AttitudeFault(tumbling: bool, rate: F64)
    @ Test-only battery state override
    port BatteryStateOverride(soc: F64)
}
