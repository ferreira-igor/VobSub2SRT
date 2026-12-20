add_executable(test_core
  test_core.c++
  ../src/langcodes.c++
  ../src/srt.c++)
target_include_directories(test_core PRIVATE ../src)

add_test(NAME core
  COMMAND test_core "${CMAKE_CURRENT_BINARY_DIR}/test-output.srt")
if(UNIX AND EXISTS "/dev/full")
  add_test(NAME output_failure COMMAND test_core --full)
endif()

add_test(NAME command_line
  COMMAND "${CMAKE_COMMAND}"
    "-DPROGRAM=$<TARGET_FILE:vobsub2srt>"
    "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/command_line.cmake")
