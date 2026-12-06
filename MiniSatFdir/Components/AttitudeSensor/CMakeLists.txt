register_fprime_library(
    AUTOCODER_INPUTS "${CMAKE_CURRENT_LIST_DIR}/AttitudeSensor.fpp"
    SOURCES "${CMAKE_CURRENT_LIST_DIR}/AttitudeSensor.cpp"
    DEPENDS MiniSatFdir_Components_Ports
)

register_fprime_ut(
    AUTOCODER_INPUTS "${CMAKE_CURRENT_LIST_DIR}/AttitudeSensor.fpp"
    SOURCES
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/AttitudeSensorTestMain.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/AttitudeSensorTester.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/AttitudeSensorTesterHelpers.cpp"
)
