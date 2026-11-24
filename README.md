# PSD-GKNM_MSTA092-2026
Project for the Production Software Development (GKNM_MSTA092) class

`matmul` is a small command line tool, that multiplies two dense matrices, so C = A*B. It uses the same tricks like my older HPC project, B is transposed first and the sum is kept in a register, just without OpenMP.

## Build

You need CMake 3.25 or newer, Ninja and a C++17 compiler, it works with GCC and also with Clang. Eigen 3.4 has to be installed before configuring, CMake finds it with `find_package` and stops if it is missing.

```bash
sudo apt install ninja-build libeigen3-dev
```

```bash
cmake --preset debug
cmake --build --preset debug
./build/debug/matmul --version
```

There is also a release and a relwithdebinfo preset. Every preset builds into its own folder under `build/`, building inside the source folder is not allowed.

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
```

By default it uses the own multiplication, with `--backend eigen` the same product is calculated by Eigen instead, the output format is the same:

```
$ ./build/debug/matmul --backend eigen tests/data/a.txt tests/data/b.txt
```

When the input is wrong, it prints `error: <reason>` and the exit status is 1.

## Benchmark

`matmul bench m k n` makes a random m x k and k x n matrix and measures only the multiplication with both backends, the result is CSV. The random numbers have a fixed seed, so every run uses the same matrices. For real numbers use the bench preset, it is a release build with `-march=native` and `-ffast-math`, so the binary is made for this CPU only. Fast math lets the compiler reorder the additions, so the results can differ in the last digits, because of this it is only used in this preset and not in the tests.

```bash
cmake --preset bench
cmake --build --preset bench
./build/bench/matmul bench 1024 1024 1024
```

`matmul random rows cols` prints a random matrix in the input format, it can be saved to a file. An optional seed can be given as the last argument, without it the seed is always 1.

## Test

```bash
ctest --preset debug
```

GoogleTest is downloaded at the first configure, it is pinned to v1.15.2 with a hash, so it is always the same version. If you don't need the tests, use `-DBUILD_TESTING=OFF`, then nothing gets downloaded.
