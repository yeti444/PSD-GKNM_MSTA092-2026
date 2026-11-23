include(FetchContent)
FetchContent_Declare(googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
  URL_HASH SHA256=7b42b4d6ed48810c5362c265a17faebe90dc2373c885e5216439d37927f02926)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(matmul_tests test_matrix.cpp test_multiply.cpp test_io.cpp)
target_link_libraries(matmul_tests PRIVATE matmul_core matmul_warnings GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(matmul_tests)
