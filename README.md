# nanomat

`nanomat`, header-only C++ library, is a toy project for me to learn about the C++ programming language.

## Dependencies

If you want to build `nanomat` from source, you will need to install the following dependencies:
- `cmake` 4.2.3
- `conan` 2.25.2
- `gcc` and `g++` 14.2.0
- `clang`, `clang++`, `clang-tidy` and `clang-format` 21.1.8

## Build Instructions

### Install depedencies with `conan`

In `conan_profiles`, there are 2 compiler profiles (`gcc14` and `clang21`) and 4 build profiles (`release`, `debug`, `asan` and `ubsan`), you can combine a compiler profile and a build profile to resolve and install the depedencies for the project:
```bash
# gcc14 + release
conan install . -pr ./conan_profiles/gcc14 -pr ./conan_profiles/release --build=missing

# clang21 + ubsan
conan install . -pr ./conan_profiles/clang21 -pr ./conan_profiles/ubsan --build=missing
```

### Build project with `cmake`

After generating the files for `cmake`, configure and build with `cmake`:
```bash
# gcc14 + release
cmake --preset conan-gcc-14-release-none
cmake --build --preset conan-gcc-14-release-none

# clang21 + ubsan
cmake --preset conan-clang-21-debug-ubsan
cmake --build --preset conan-clang-21-debug-ubsan

# gcc14 + debug + clang-tidy
cmake --preset conan-gcc-14-debug-none -DRUN_CLANG_TIDY=ON
cmake --build --preset conan-gcc-14-debug-none
```

### Run tests

Unit tests are created with the [`GoogleTest`](https://github.com/google/googletest) framework:

```bash
# gcc14 + release
ctest --preset conan-gcc-14-release-none

# clang21 + ubsan
ctest --preset conan-clang-21-debug-ubsan
```

### Run benchmarks

Benchmarks are created with the [`Benchmark`](https://github.com/google/benchmark) framework:

```bash
# gcc14 + release
./build/gcc-14-release-none/benchmarks/bench_nanomat

# clang21 + ubsan
./build/clang-21-debug-ubsan/benchmarks/bench_nanomat
```