module MiniSatFdir {
    @ Eclipse state and effective panel illumination
    port Illumination(inEclipse: bool, sunFactor: F64)
    @ Request that nonessential loads be disabled
    port ShedLoads()
    @ Electrical load available for thermal heating
    port HeatInput(loadWatts: F64)
}
