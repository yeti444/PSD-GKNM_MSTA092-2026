include(FetchContent)
FetchContent_Declare(googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
  URL_HASH SHA256=7b42b4d6ed48810c5362c265a17faebe90dc2373c885e5216439d37927f02926)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(matmul_tests test_matrix.cpp test_multiply.cpp test_io.cpp test_backends.cpp)
target_link_libraries(matmul_tests PRIVATE matmul_core matmul_warnings GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(matmul_tests)

add_test(NAME cli_gold
  COMMAND ${CMAKE_COMMAND}
    -DEXE=$<TARGET_FILE:matmul>
    -DA=${CMAKE_CURRENT_SOURCE_DIR}/data/a.txt
    -DB=${CMAKE_CURRENT_SOURCE_DIR}/data/b.txt
    -DGOLD=${CMAKE_CURRENT_SOURCE_DIR}/data/ab.gold
    -P ${CMAKE_CURRENT_SOURCE_DIR}/compare_output.cmake)

add_test(NAME cli_rejects_mismatch
  COMMAND matmul ${CMAKE_CURRENT_SOURCE_DIR}/data/a.txt ${CMAKE_CURRENT_SOURCE_DIR}/data/a.txt)
set_tests_properties(cli_rejects_mismatch PROPERTIES PASS_REGULAR_EXPRESSION "error: cannot multiply 2x3 by 2x3")

add_test(NAME cli_bench COMMAND matmul bench 8 8 8)
set_tests_properties(cli_bench PROPERTIES PASS_REGULAR_EXPRESSION "native,8,8,8,.*eigen,8,8,8,")

add_test(NAME cli_random COMMAND matmul random 2 3)
set_tests_properties(cli_random PROPERTIES PASS_REGULAR_EXPRESSION "^2 3\n")
