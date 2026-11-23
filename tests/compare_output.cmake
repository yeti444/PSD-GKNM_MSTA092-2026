execute_process(
  COMMAND ${EXE} ${A} ${B}
  OUTPUT_VARIABLE actual
  RESULT_VARIABLE status)
file(READ ${GOLD} expected)

if(NOT status EQUAL 0)
  message(FATAL_ERROR "matmul exited with ${status}")
endif()
if(NOT actual STREQUAL expected)
  message(FATAL_ERROR "output differs from ${GOLD}\n--- got ---\n${actual}--- expected ---\n${expected}")
endif()
