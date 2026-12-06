register_fprime_library(
    AUTOCODER_INPUTS "${CMAKE_CURRENT_LIST_DIR}/ThermalManager.fpp"
    SOURCES "${CMAKE_CURRENT_LIST_DIR}/ThermalManager.cpp"
    DEPENDS MiniSatFdir_Components_Ports
)

register_fprime_ut(
    AUTOCODER_INPUTS "${CMAKE_CURRENT_LIST_DIR}/ThermalManager.fpp"
    SOURCES
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/ThermalManagerTestMain.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/ThermalManagerTester.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/ThermalManagerTesterHelpers.cpp"
)
