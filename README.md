# PSD-GKNM_MSTA092-2026
Project for the Production Software Development (GKNM_MSTA092) class

`matmul` multiplies dense matrices (C = A·B) with interchangeable kernels.

## Build

Requirements: CMake 3.25+, Ninja, a C++17 compiler (GCC or Clang).

```bash
cmake --preset debug          # or: release, relwithdebinfo
cmake --build --preset debug
./build/debug/matmul --version
```

Each preset builds into its own directory under `build/`. In-source builds
are rejected.
