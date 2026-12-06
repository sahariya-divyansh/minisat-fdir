register_fprime_library(
    AUTOCODER_INPUTS "${CMAKE_CURRENT_LIST_DIR}/ModeMachine.fpp" "${CMAKE_CURRENT_LIST_DIR}/ModeManager.fpp"
    SOURCES "${CMAKE_CURRENT_LIST_DIR}/ModeManager.cpp"
    DEPENDS MiniSatFdir_Components_Ports
)
register_fprime_ut(
    AUTOCODER_INPUTS "${CMAKE_CURRENT_LIST_DIR}/ModeMachine.fpp" "${CMAKE_CURRENT_LIST_DIR}/ModeManager.fpp"
    SOURCES "${CMAKE_CURRENT_LIST_DIR}/test/ut/ModeManagerTestMain.cpp" "${CMAKE_CURRENT_LIST_DIR}/test/ut/ModeManagerTester.cpp" "${CMAKE_CURRENT_LIST_DIR}/test/ut/ModeManagerTesterHelpers.cpp"
)
