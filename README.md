# nanomat

`nanomat`, header-only C++ library, is a toy project for me to learn about the C++ programming language.

## Dependencies

If you want to build `nanomat` from source, you will need to install the following dependencies:
- `cmake` 4.2.3
- `conan` 2.25.2
- `gcc` and `g++` 14.2.0
- `clang`, `clang++`, `clang-tidy` and `clang-format` 21.1.8

## Build Instructions

### Create `conan` profile

Create `conan` profiles for either `gcc14` or `clang21`:
```bash
# gcc14
conan profile detect --name gcc14 --force

# clang21
conan profile detect --name clang21 --force
```

Make sure you edit the file in `~/.conan2/profiles/gcc14` or `~/.conan2/profiles/clang21` to use the correct compilers.

### Install depedencies with `conan`

Install dependencies with `conan`:
```bash
# gcc14
conan install . -pr=./conan_profiles/gcc14 -pr=./conan_profiles/release --build=missing
conan install . -pr=./conan_profiles/gcc14 -pr=./conan_profiles/debug --build=missing
conan install . -pr=./conan_profiles/gcc14 -pr=./conan_profiles/asan --build=missing
conan install . -pr=./conan_profiles/gcc14 -pr=./conan_profiles/ubsan --build=missing

# clang21
conan install . -pr=./conan_profiles/clang21 -pr=./conan_profiles/release --build=missing
conan install . -pr=./conan_profiles/clang21 -pr=./conan_profiles/debug --build=missing
conan install . -pr=./conan_profiles/clang21 -pr=./conan_profiles/asan --build=missing
conan install . -pr=./conan_profiles/clang21 -pr=./conan_profiles/ubsan --build=missing
```

### Build project with `cmake`

Build project with `cmake`:
```bash
# Release
cmake --preset conan-release
cmake --build --preset conan-release

# Debug / Debug (ASan) / Debug (UBSan)
cmake --preset conan-debug
cmake --build --preset conan-debug
```

### Run tests

Unit tests are created with the [`GoogleTest`](https://github.com/google/googletest) framework:

```bash
# Release
ctest --preset conan-release

# Debug / Debug (ASan) / Debug (UBSan)
ctest --preset conan-debug
```

### Run benchmarks

Benchmarks are created with the [`Benchmark`](https://github.com/google/benchmark) framework:

```bash
# Release
./build/Release/benchmarks/bench_nanomat

# Debug / Debug (ASan) / Debug (UBSan)
./build/Debug/benchmarks/bench_nanomat
```