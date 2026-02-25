# Build Systems

The 2 most popular build systems used in C++ projects are `CMake` and `Meson`.

I will go with `CMake`:
- Industry Standards: Many large open source C++ projects use `CMake` and `Meson` is relatively newer.
- Extensibility: `CMake`'s scripting language is Turing-complete so technically, we can have arbitrarily complex build scripts if needed, compared to `Meson`'s more "opinionated" build system.

Since the main reason for this project is for me to learn more about practical C++ skills, I think `CMake` will be more suitable.

# Test Framework

From research, it seems like these are some of the popular test frameworks:
- `GoogleTest`
- `Catch2`
- `Doctest`
- `Boost.Test`

I will go with `GoogleTest`:
- Industry Standards: Many large open source projects and big tech companies use this
- Mocking: Has powerful mocking libary (`GMock`) to test more complex systems (e.g. GPU behaviours?)
- Feature Rich: Has parameterized tests (good for testing our linear algebra operations later with different random values in matrices of different sizes)

# Benchmark Framework

I will go with Google's `Benchmark`:
- Industry Standards: Very widely used
- Anti-Optimization: Prevents compiler from skipping math logic if it thinks results not being used 

# Formatter + Linter

I will go with `Clang-Format` and `Clang-Tidy` as they seem to be open source and industry best practice.

# Package Manger

From research, it seems like these are some of the popular package managers:
- `vcpkg`
- `Conan`
- `CPM.cmake` / `FetchContent`

Although I think there will not be many dependencies for this toy project, I will still go with `Conan` as it seems to be the preferred choice for large enterprises and offers more control over the versioning of the packages and I think that there will be value in learning this framework.

# Compiler

From research, these are the popular C++ compilers:
- `gcc`
- `clang`
- `msvc`

I will develop the project mostly with `clang`:
- Sanitizers: `clang` has the best integration with sanitizers (e.g. `ASan`, `UBSan`)
- Diagnostic Clarity: `clang`'s error messages are more clear than `gcc`'s, so the development speed should be faster with `clang`
- Modern C++ support: C++20 is fully supported, C++23 almost 100% supported in `clang` 19 and 20

However, I will also periodically compile with `gcc` (and also during CI later down the road) to ensure that both compilers pass the tests (both compilers interpret C++ standards slightly differently for edge cases)

# CMake Minimum Version

Since we are aiming to support C++20 features, I think we need `CMake` to at least be 3.20, where is it reliable for production. It also supports `CMake` presets which we will use to share configurations across different environments and CI integration.

# Project Structure

Since I am using `CMake` for this header-only library, this is the project structure I will use:

nanomat/
├── CMakeLists.txt
├── conanfile.txt
├── .clang-format
├── .clang-tidy
|
├── include/
|   └── nanomat/
|       └── matrix.hpp
|       └── vector.hpp
|       └── details/
|           └── simd_kernels.hpp
|
├── tests/
|   └── CMakeLists.txt
|   └── test_matrix.cpp
|
├── benchmarks/
|   └── CMakeLists.txt
|   └── bench_multiply.cpp
|
├── docs/
|
├── examples/

I will add in `src` folder later on down the line when:
- Explicit template instantiations
- CUDA kernels
- Any runtime dispatch logic