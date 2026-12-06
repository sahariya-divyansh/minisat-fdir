register_fprime_library(
    AUTOCODER_INPUTS "${CMAKE_CURRENT_LIST_DIR}/PowerManager.fpp"
    SOURCES "${CMAKE_CURRENT_LIST_DIR}/PowerManager.cpp"
    DEPENDS MiniSatFdir_Components_Ports
)

register_fprime_ut(
    AUTOCODER_INPUTS "${CMAKE_CURRENT_LIST_DIR}/PowerManager.fpp"
    SOURCES
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/PowerManagerTestMain.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/PowerManagerTester.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/PowerManagerTesterHelpers.cpp"
)
