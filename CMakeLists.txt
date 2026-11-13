cmake_minimum_required(VERSION 3.15...3.28)

# Refuse to configure inside the source tree; build output belongs in build/.
if("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
  message(FATAL_ERROR
    "In-source builds are not allowed. Use a preset, e.g. "
    "'cmake --preset debug', or 'cmake -S . -B build'. "
    "Remove CMakeCache.txt and CMakeFiles/ from the source directory first.")
endif()

project(matmul
  VERSION 0.1.0
  DESCRIPTION "Dense matrix-matrix multiplication with interchangeable kernels"
  LANGUAGES CXX)

option(MATMUL_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# Warning flags live on an interface target so every project target can link
# it, while third-party code pulled in later stays unaffected.
add_library(matmul_warnings INTERFACE)
target_compile_options(matmul_warnings INTERFACE
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Wshadow -Wconversion>
  $<$<AND:$<BOOL:${MATMUL_WARNINGS_AS_ERRORS}>,$<CXX_COMPILER_ID:GNU,Clang>>:-Werror>)

# Embed the version and the git commit into the binary (matmul --version).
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

add_executable(matmul src/main.cpp)
target_compile_features(matmul PRIVATE cxx_std_17)
set_target_properties(matmul PROPERTIES CXX_EXTENSIONS OFF)
target_include_directories(matmul PRIVATE ${PROJECT_BINARY_DIR}/generated)
target_link_libraries(matmul PRIVATE matmul_warnings)
