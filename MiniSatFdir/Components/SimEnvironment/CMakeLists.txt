register_fprime_library(
    AUTOCODER_INPUTS "${CMAKE_CURRENT_LIST_DIR}/SimEnvironment.fpp"
    SOURCES "${CMAKE_CURRENT_LIST_DIR}/SimEnvironment.cpp"
    DEPENDS MiniSatFdir_Components_Ports
)

register_fprime_ut(
    AUTOCODER_INPUTS "${CMAKE_CURRENT_LIST_DIR}/SimEnvironment.fpp"
    SOURCES
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/SimEnvironmentTestMain.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/SimEnvironmentTester.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/SimEnvironmentTesterHelpers.cpp"
)
