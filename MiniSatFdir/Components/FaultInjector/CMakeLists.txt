register_fprime_library(
    AUTOCODER_INPUTS "${CMAKE_CURRENT_LIST_DIR}/FaultInjector.fpp"
    SOURCES "${CMAKE_CURRENT_LIST_DIR}/FaultInjector.cpp"
    DEPENDS MiniSatFdir_Components_Ports
)
register_fprime_ut(
    AUTOCODER_INPUTS "${CMAKE_CURRENT_LIST_DIR}/FaultInjector.fpp"
    SOURCES "${CMAKE_CURRENT_LIST_DIR}/test/ut/FaultInjectorTestMain.cpp" "${CMAKE_CURRENT_LIST_DIR}/test/ut/FaultInjectorTester.cpp" "${CMAKE_CURRENT_LIST_DIR}/test/ut/FaultInjectorTesterHelpers.cpp"
)
