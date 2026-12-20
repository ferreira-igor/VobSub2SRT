foreach(help_option --help -h)
  execute_process(COMMAND "${PROGRAM}" "${help_option}"
    RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE error)
  if(NOT result STREQUAL "0" OR NOT "${output}${error}" MATCHES "usage:")
    message(FATAL_ERROR "${help_option} failed: ${result}\n${output}${error}")
  endif()
endforeach()

execute_process(COMMAND "${PROGRAM}" -- -missing-subtitle
  RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE error)
if(result STREQUAL "0" OR NOT "${output}${error}" MATCHES "Couldn't open VobSub files '-missing-subtitle")
  message(FATAL_ERROR "Option terminator failed: ${result}\n${output}${error}")
endif()

execute_process(COMMAND "${PROGRAM}" --not-an-option
  RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE error)
if(result STREQUAL "0" OR NOT "${output}${error}" MATCHES "unknown option")
  message(FATAL_ERROR "Invalid option was not rejected: ${result}\n${output}${error}")
endif()

execute_process(COMMAND "${PROGRAM}" --not-an-option --help
  RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE error)
if(result STREQUAL "0" OR NOT "${output}${error}" MATCHES "unknown option")
  message(FATAL_ERROR "Invalid option before help was not rejected: ${result}\n${output}${error}")
endif()

set(fixture "${TEST_DIR}/unknown-language")
file(WRITE "${fixture}.idx" "# VobSub index file, v7 (do not modify this line!)\nsize: 720x480\nlangidx: 0\nid: xx, index: 0\n")
file(WRITE "${fixture}.sub" "")
execute_process(COMMAND "${PROGRAM}" "${fixture}"
  RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE error)
if(result STREQUAL "0" OR NOT "${output}${error}" MATCHES "Unknown subtitle language 'xx'")
  message(FATAL_ERROR "Unknown language was not rejected: ${result}\n${output}${error}")
endif()

execute_process(COMMAND "${PROGRAM}" --lang xx "${fixture}"
  RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE error)
if(result STREQUAL "0" OR NOT "${output}${error}" MATCHES "Unknown subtitle language 'xx'")
  message(FATAL_ERROR "Unknown selected language was not rejected: ${result}\n${output}${error}")
endif()

execute_process(COMMAND "${PROGRAM}" --tesseract-lang eng "${fixture}"
  RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE error)
file(REMOVE "${fixture}.idx" "${fixture}.sub" "${fixture}.srt")
if(NOT result STREQUAL "0")
  message(FATAL_ERROR "Explicit OCR language failed: ${result}\n${output}${error}")
endif()
