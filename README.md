# PSD-GKNM_MSTA092-2026
Project for the Production Software Development (GKNM_MSTA092) class

`matmul` is a small command line tool, that multiplies two dense matrices, so C = A*B. It uses the same tricks like my older HPC project, B is transposed first and the sum is kept in a register, just without OpenMP.

## Build

You need CMake 3.25 or newer, Ninja and a C++17 compiler, it works with GCC and also with Clang.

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

When the input is wrong, it prints `error: <reason>` and the exit status is 1.

## Test

```bash
ctest --preset debug
```

GoogleTest is downloaded at the first configure, it is pinned to v1.15.2 with a hash, so it is always the same version. If you don't need the tests, use `-DBUILD_TESTING=OFF`, then nothing gets downloaded.
