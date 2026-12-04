cmake_minimum_required(VERSION 3.15...3.28)

if("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
  message(FATAL_ERROR
    "In-source build. Delete CMakeCache.txt and CMakeFiles/, "
    "then run: cmake --preset debug")
endif()

project(matmul
  VERSION 1.0.3
  DESCRIPTION "Dense matrix-matrix multiplication with interchangeable kernels"
  LANGUAGES CXX)

option(MATMUL_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

add_library(matmul_warnings INTERFACE)
target_compile_options(matmul_warnings INTERFACE
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wnon-virtual-dtor -Wold-style-cast>
  $<$<AND:$<BOOL:${MATMUL_WARNINGS_AS_ERRORS}>,$<CXX_COMPILER_ID:GNU,Clang>>:-Werror>)

find_package(Git QUIET)
set(MATMUL_GIT_COMMIT "unknown")
if(GIT_FOUND)
  execute_process(
    COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
    OUTPUT_VARIABLE MATMUL_GIT_COMMIT
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET)
endif()
configure_file(src/version.hpp.in ${PROJECT_BINARY_DIR}/generated/version.hpp @ONLY)

find_package(Eigen3 REQUIRED NO_MODULE)
if(Eigen3_VERSION VERSION_LESS 3.4)
  message(FATAL_ERROR "Eigen 3.4 or newer is needed, found ${Eigen3_VERSION}")
endif()

add_library(matmul_core src/matrix.cpp src/multiply.cpp src/multiplier.cpp src/io.cpp src/bench.cpp)
target_compile_features(matmul_core PUBLIC cxx_std_17)
target_include_directories(matmul_core PUBLIC src)
target_link_libraries(matmul_core PRIVATE matmul_warnings Eigen3::Eigen)

add_executable(matmul src/main.cpp)
target_compile_features(matmul PRIVATE cxx_std_17)
target_include_directories(matmul PRIVATE ${PROJECT_BINARY_DIR}/generated)
target_link_libraries(matmul PRIVATE matmul_core matmul_warnings)

set_target_properties(matmul_core matmul PROPERTIES CXX_EXTENSIONS OFF)

include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
