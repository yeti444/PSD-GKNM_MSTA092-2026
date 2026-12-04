# PSD-GKNM_MSTA092-2026
Project for the Production Software Development (GKNM_MSTA092) class

`matmul` is a small command line tool, that multiplies two dense matrices, so C = A*B. B is transposed first and the sum is kept in a register, this way the inner loop reads the memory in order. The multiplication runs on a single thread. Eigen is built in as a second backend, to compare the results and the speed.

## Build

You need CMake 3.25 or newer, Ninja, a C++17 compiler and Eigen 3.4 or newer. CMake finds Eigen with `find_package` and stops with an error if it is missing.

On Debian or Ubuntu:

```bash
sudo apt install ninja-build libeigen3-dev
cmake --preset debug
cmake --build --preset debug
```

On Fedora:

```bash
sudo dnf install gcc-c++ cmake ninja-build eigen3-devel libasan libubsan
cmake --preset debug
cmake --build --preset debug
```

There are also release, relwithdebinfo, bench, asan and coverage presets. Each one builds into its own folder under `build/`.

## Usage

A matrix file starts with a `rows cols` line, after that the values follow row by row:

```
$ cat tests/data/a.txt
2 3
1 2 3
4 5 6
$ ./build/debug/matmul tests/data/a.txt tests/data/b.txt
2 2
58 64
139 154
$ ./build/debug/matmul --backend eigen tests/data/a.txt tests/data/b.txt
```

When the input is wrong, the program prints `error: <reason>` and the exit status is 1.

## Benchmark

`matmul bench m k n` multiplies random matrices with a fixed seed and measures both backends. The bench preset is a release build with `-march=native` and `-ffast-math`. Fast math is only used here, because it can change the last digits of the result.

```bash
cmake --preset bench && cmake --build --preset bench
./build/bench/matmul bench 1024 1024 1024
```

Results on my laptop, in GFLOP/s:

| Size | own, no fast math | own, fast math | Eigen |
|---|---|---|---|
| 256 | 3.1 | 9.3 | 19 to 25 |
| 512 | 2.8 | 8.3 | 19 to 33 |
| 1024 | 2.6 | 9.2 | 35 |

Fast math lets the compiler vectorize the sum. Eigen is still faster, because it also splits the matrices into blocks, that fit into the cache.

## Test

```bash
ctest --preset debug
```

The unit tests check the parts on small cases that were calculated by hand. The verification test compares the own multiplication with Eigen on random matrices, and the regression test compares the program output with `tests/data/ab.gold`. In CI the tests also run with AddressSanitizer and UBSan, under Valgrind, with cppcheck and with lcov coverage, which was 88.8% of the lines in `src`.

## Design

The backends use the Strategy pattern. `Multiplier` is a small interface and `makeMultiplier` picks the native or the Eigen one by name. The Eigen backend is also an Adapter, it puts a row-major `Eigen::Map` on the own buffer, so nothing is copied. Errors are thrown where they happen and caught once in `main`.

Eigen is needed by the program, so it comes from the system with `find_package`. GoogleTest is only needed for the tests, so it is downloaded with FetchContent and pinned by hash.

## Licenses

The project is licensed under GPL-3.0, see `LICENSE`.

| Library | Version | License | Used for |
|---|---|---|---|
| Eigen | 3.4 or newer | MPL-2.0 | second backend, verification test |
| GoogleTest | 1.15.2 | BSD-3-Clause | unit tests |
