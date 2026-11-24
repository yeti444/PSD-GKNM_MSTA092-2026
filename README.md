# PSD-GKNM_MSTA092-2026
Project for the Production Software Development (GKNM_MSTA092) class

`matmul` is a small command line tool, that multiplies two dense matrices, so C = A*B. It uses the same tricks like my older HPC project, B is transposed first and the sum is kept in a register, just without OpenMP. Eigen is also built in as a second backend, so the results and the speed can be compared to a real library.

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

Results on my laptop with the bench preset, in GFLOP/s:

| Size | own, no fast math | own, fast math | Eigen |
|---|---|---|---|
| 256 | 3.1 | 9.3 | 19 to 25 |
| 512 | 2.8 | 8.3 | 19 to 33 |
| 1024 | 2.6 | 9.2 | 35 |

Fast math made the own version around three times faster, because only with it the compiler is allowed to vectorize the sum. Eigen is still faster at the bigger sizes, it also splits the matrices into blocks, that fit into the cache, this is something my version does not do.

## Test

```bash
ctest --preset debug
```

GoogleTest is downloaded at the first configure, it is pinned to v1.15.2 with a hash, so it is always the same version. If you don't need the tests, use `-DBUILD_TESTING=OFF`, then nothing gets downloaded.

There are three kind of tests. Unit tests check the matrix class, the file reading and the multiplication with a product, that was calculated by hand. The verification test compares the own multiplication to Eigen on random matrices with different shapes. The regression test runs the real program on `tests/data` and the output has to be exactly the same as `ab.gold`, there are also some small tests for the error message, `bench` and `random`.

The code is also checked with these tools, all of them run in CI too:

```bash
cmake --preset asan && cmake --build --preset asan && ctest --preset asan

cmake --preset debug -DMEMORYCHECK_COMMAND_OPTIONS="--leak-check=full --error-exitcode=1"
cmake --build --preset debug
ctest --test-dir build/debug -T memcheck -E cli_gold

cppcheck --enable=warning,style,performance,portability --std=c++17 --error-exitcode=1 -q -I src src

cmake --preset coverage && cmake --build --preset coverage && ctest --preset coverage
```

The asan preset uses AddressSanitizer and UBSan, the memcheck run uses Valgrind. The gold test is left out from Valgrind, because there it would only check the cmake script and not the program. The coverage report is made with lcov in CI and it can be downloaded from the run as an artifact, the line coverage of `src` was 88.9% when I checked it.

## Design

The code is split into small parts. `Matrix` stores the values in one row-major `std::vector`, `io` reads and writes the text format, `multiply` is the own algorithm and `main` only handles the arguments. Errors are thrown as exceptions where the problem is found and they are caught only once in `main`, there is no fallback anywhere.

The backends use the Strategy pattern. `Multiplier` is a small interface with one function, `makeMultiplier` gives back the native or the Eigen version by its name, so `main` does not know the concrete classes. The Eigen backend is also an Adapter, it puts an `Eigen::Map` on the own buffer, so nothing is copied. Eigen is column-major by default, because of this the map is declared row-major, like the `Matrix` class.

The two libraries are added in different ways on purpose. Eigen is needed by the program, so it comes from the system with `find_package`, like a normal library. GoogleTest is only needed for the tests, so it is downloaded with FetchContent and pinned by hash, the user does not have to install it.

Warnings are strict, `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wnon-virtual-dtor -Wold-style-cast`, and the presets turn them into errors. They are only on our own targets, so Eigen and GoogleTest are not affected.

## Licenses

The project is licensed under GPL-3.0, see `LICENSE`. Used libraries:

| Library | Version | License | Used for |
|---|---|---|---|
| Eigen | 3.4 | MPL-2.0 | second backend, verification test |
| GoogleTest | 1.15.2 | BSD-3-Clause | unit tests |
