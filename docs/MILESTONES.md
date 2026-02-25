# nanomat — Milestones

## Overview

Each milestone builds on the previous. Within each milestone, items marked **[MLE]** or
**[Quant]** are track-specific — choose one or both based on your career focus. Unmarked
items are **core** and required regardless of track.

Milestones are structured as:
- **Learning goals**: C++ concepts and industry skills you'll gain
- **Deliverables**: What you'll build
- **Acceptance criteria**: How you know you're done
- **Industry relevance**: Why this matters for MLE / quant roles

## Target Hardware

- **CPU**: AMD Ryzen 7 7800X3D (Zen 4, 8C/16T, 96 MB L3 V-Cache)
  - Full AVX-512 support (including BF16, VNNI, VBMI2)
  - AVX2, SSE4.2
  - 64-byte alignment required for AVX-512
- **GPU**: NVIDIA RTX 4090 (Ada Lovelace, SM 8.9, 24 GB VRAM)

SIMD work targets this specific CPU (Zen 4 / AVX-512). The library architecture should
use a thin backend abstraction so that other architectures *could* be added later, but
implementing multiple backends is not a goal of this project.

**V-Cache note**: The 7800X3D's 96 MB L3 is 3x larger than standard Zen 4 (32 MB).
Cache-aware algorithms will behave differently on this chip — tiling strategies that
spill to RAM on other CPUs may fit entirely in L3 here. Be aware of this when
interpreting benchmark results.

---

## Milestone 1: Project Setup & Toolchain (Beginner)

**Learning goals:**
- C++20 compilation and toolchain setup
- Build system design and dependency management
- Project structure conventions in production C++ projects
- Testing and benchmarking infrastructure
- Sanitizer integration as a first-class build concern

**Deliverables:**
1. Research and choose tooling (build system, test framework, benchmark framework,
   formatter, linter, package manager). Document your reasoning.
2. Set up the build system with at minimum these configurations:
   - **Debug**: `-O0 -g` with `-Wall -Wextra -Wpedantic -Werror`
   - **Release**: `-O3 -DNDEBUG`
   - **ASan**: Debug + AddressSanitizer (`-fsanitize=address`)
   - **UBSan**: Debug + UndefinedBehaviorSanitizer (`-fsanitize=undefined`)
3. Configure formatter and linter
4. Write a "hello world" test to verify the test framework works
5. Write a "hello world" benchmark to verify the benchmark framework works
6. Design and document the project directory structure
7. Update `CLAUDE.md` with your tooling decisions

**Acceptance criteria:**
- Build succeeds with zero warnings on at least one major compiler
- Tests run and pass under Debug, ASan, and UBSan configurations
- Benchmark runs and produces output
- Formatter and linter are configured and runnable

**Industry relevance:**
- Every production C++ codebase uses CMake or Bazel. Knowing how to set up and maintain
  a build system is expected from day one.
- HFT firms and ML infra teams care deeply about build reproducibility and CI hygiene.
- Running sanitizers is not optional in production C++ — "it runs" is not the same as
  "it doesn't exhibit undefined behavior." Integrating sanitizers from day one is
  standard practice at top firms.

---

## Milestone 2: Dense Vector (Beginner)

**Learning goals:**
- RAII (Resource Acquisition Is Initialization)
- Rule of Five (destructor, copy/move constructors, copy/move assignment)
- Operator overloading (`+`, `-`, `*`, `[]`, `<<`)
- Templates (basic: parameterize on scalar type)
- `const` correctness
- Move semantics and avoiding unnecessary copies
- Iterator support (begin/end)

**Deliverables:**
1. `Vector<T>` class template — dynamically-sized, heap-allocated
2. Construction: default, sized, initializer list, copy, move
3. Element access: `operator[]`, `.at()` (bounds-checked)
4. Arithmetic: vector + vector, vector - vector, scalar * vector, dot product
5. Utilities: `.size()`, `.data()`, `operator<<` for printing
6. Iterator support: `begin()`, `end()` (range-for loop compatible)
7. Comprehensive tests covering all operations, edge cases, and exception behavior

**Acceptance criteria:**
- All Rule of Five members are correctly implemented
- No memory leaks (verify with ASan)
- Move construction/assignment leaves source in a valid empty state
- Tests pass under Debug, ASan, and UBSan builds
- Code compiles with zero warnings

**Industry relevance:**
- RAII and move semantics are the foundation of safe, performant C++.
  Every interview and every codebase expects fluency here.
- Understanding when copies happen vs moves is critical for low-latency code.

---

## Milestone 3: Dense Matrix (Beginner → Intermediate)

**Learning goals:**
- 2D data layout decisions (row-major vs column-major) and their cache implications
- Template design for matrix dimensions (runtime-sized for now)
- Operator overloading for matrix algebra
- Naive matrix multiplication and its performance characteristics

**Deliverables:**
1. `Matrix<T>` class template — runtime-sized, contiguous storage (1D array internally)
2. Construction: default, sized (rows x cols), initializer list (nested), copy, move
3. Element access: `operator()(row, col)`, `.at(row, col)` (bounds-checked)
4. Arithmetic: matrix +/- matrix, scalar * matrix, matrix * vector, matrix * matrix
5. Utilities: `.rows()`, `.cols()`, `.data()`, `.transpose()`, `operator<<`
6. Identity matrix factory: `Matrix<T>::identity(n)`
7. Tests covering all operations, dimension mismatches, and edge cases

**Acceptance criteria:**
- Document your storage layout choice (row-major vs column-major) and justify it
- Naive matmul works correctly for all compatible dimensions
- No memory leaks
- Tests pass under ASan and UBSan

**Industry relevance:**
- Row-major vs column-major is a real decision in every numerical library
  (NumPy is row-major, BLAS/Fortran is column-major, Eigen supports both).
- Understanding data layout is the first step to cache optimization — the single
  most impactful performance skill for both quant and ML roles.

---

## Milestone 4: Modern C++20 Refinement (Intermediate)

**Learning goals:**
- C++20 Concepts: constraining template parameters
- `std::span` for non-owning views
- `constexpr` computation
- `noexcept` correctness
- Strong type safety and preventing misuse at compile time
- Numerical stability techniques for floating-point reductions

**Deliverables:**
1. Define concepts: `Scalar` (arithmetic types), `FloatingPoint`, etc.
2. Constrain `Vector<T>` and `Matrix<T>` with concepts
3. Add `std::span`-based accessors (row views, column views for Matrix)
4. Make small operations `constexpr` where possible (e.g., vector dot product
   on fixed-size data)
5. Audit and apply `noexcept` to all non-throwing operations
6. **[Quant]**: Compile-time dimension checking — add `StaticVector<T, N>` and
   `StaticMatrix<T, Rows, Cols>` with dimensions as template parameters.
   Dimension mismatches become compile errors.
7. **[MLE]**: Add common reduction operations — `.sum()`, `.mean()`, `.norm()`,
   `.min()`, `.max()`, `.argmin()`, `.argmax()`. Implement at least two
   numerically stable summation strategies:
   - **Kahan summation**: O(1) error, but serializes the accumulation loop
     (loop-carried dependency on the compensation term)
   - **Pairwise summation**: O(log n) error, but SIMD-friendly (no loop-carried
     dependency). This is what NumPy uses internally.
   - Benchmark both and document the tradeoff.
8. Tests and benchmarks for all new functionality

**Acceptance criteria:**
- Using `Vector<std::string>` (or other non-arithmetic type) produces a clear
  compile error from the concept constraint
- `std::span`-based views work with range-for and standard algorithms
- `constexpr` operations can be evaluated at compile time (verify with `static_assert`)
- **[Quant]**: `StaticMatrix<float,3,4> * StaticMatrix<float,5,2>` fails at compile time
- **[MLE]**: `.sum()` on large vectors (100M+ floats) matches expected value within
  floating-point tolerance. Benchmark shows Kahan vs pairwise tradeoff clearly.

**Industry relevance:**
- Concepts are the modern replacement for SFINAE — cleaner error messages,
  self-documenting APIs. Top firms are adopting C++20 and expect this.
- `std::span` replaces raw pointer + size pairs — safer, zero-cost, idiomatic.
- **[Quant]**: Compile-time dimension checking is exactly how Eigen works. HFT code
  that mismatches matrix dimensions at runtime is a costly bug.
- **[MLE]**: Numerical stability in reductions matters when training ML models.
  Understanding *why* pairwise summation is preferred over Kahan in vectorized code
  (loop-carried dependency kills SIMD throughput) is exactly the kind of insight
  that distinguishes strong MLE candidates.

---

## Milestone 5: Expression Templates & Lazy Evaluation (Intermediate → Advanced)

**Learning goals:**
- Expression templates pattern (avoid temporaries in chained operations)
- CRTP (Curiously Recurring Template Pattern)
- Template metaprogramming
- Understanding Eigen's core design philosophy
- Debugging and inspecting template-generated types

**Deliverables:**
1. Implement expression templates so that `a + b + c` produces a single evaluation
   loop instead of two temporaries
2. Support lazy evaluation for element-wise operations (+, -, scalar *)
3. Explicit `.eval()` method to force evaluation
4. Benchmark: compare `a + b + c` with and without expression templates.
   Measure allocation count and runtime.
5. Tests ensuring expression template results match eager evaluation exactly
6. **Expression tree debugging**: Build a way to visualize/inspect the expression
   type tree at compile time. Approaches to explore:
   - A `type_name<T>()` utility that prints the deduced expression type
   - Deliberate `static_assert(false, ...)` that shows the full type in the error
   - A `depth` or `node_count` constexpr on expression types
   - The goal: given `auto expr = a + b * c - d`, you can "see" that the compiler
     built `Sub<Add<Vector, Mul<Vector, Vector>>, Vector>` (or whatever your
     type tree looks like). Understanding how the compiler sees your expressions
     is essential for debugging template metaprogramming.

**Acceptance criteria:**
- `a + b + c` allocates only one result vector (no intermediates)
- Benchmark shows measurable improvement for chained operations on large vectors
- All existing tests still pass (expression templates are an optimization,
  not a behavior change)
- You can inspect and explain the expression type tree for a non-trivial expression

**Industry relevance:**
- Eigen, Blaze, and most serious C++ linear algebra libraries use expression templates.
  Understanding this pattern is essential for reading and contributing to these codebases.
- Expression templates demonstrate advanced template metaprogramming — a common
  interview topic at quant firms.
- Being able to *debug* template metaprogramming (read compiler errors, inspect types)
  is what separates productive C++ developers from those who copy-paste template code
  without understanding it.

---

## Milestone 6: SIMD & Cache Optimization (Advanced)

**Learning goals:**
- SIMD intrinsics (SSE4.2, AVX2, AVX-512) targeting Zen 4 specifically
- Cache-aware algorithms (loop tiling / blocking for matmul)
- Memory alignment (`alignas`, aligned allocation, 64-byte for AVX-512)
- Custom allocators
- Small Buffer Optimization (SBO)
- Profiling tools (perf, cachegrind, compiler auto-vectorization reports)

**Deliverables:**
1. Aligned memory allocation for Vector and Matrix storage (64-byte aligned
   for AVX-512). Use `std::aligned_alloc` (or equivalent) with a custom deleter
   wrapping `std::unique_ptr`.
2. SIMD-accelerated vector operations (dot product, element-wise ops)
   using AVX-512 intrinsics. Write behind a thin backend abstraction (e.g.,
   `simd_backend` traits struct) so the design *could* support other ISAs
   later, but only implement the AVX-512 backend.
3. Tiled/blocked matrix multiplication
4. Custom aligned allocator compatible with STL containers
5. **Small Buffer Optimization (SBO)**: Design `Vector<T>` to store up to N
   elements on the stack (e.g., N=8 for doubles, fitting one AVX-512 register)
   and only heap-allocate for larger sizes. This avoids heap allocation for the
   very common case of small vectors (3D coordinates, RGBA, quaternions).
6. Benchmark suite comparing:
   - Naive vs tiled matmul
   - Scalar vs SIMD vector ops
   - Heap-allocated vs SBO vectors for small sizes
   - Your library vs Eigen vs OpenBLAS (for key operations)
7. **[Quant]**: Custom memory pool allocator — pre-allocate a pool, serve
   fixed-size blocks with O(1) alloc/free. No system allocator calls in the hot path.
8. **[MLE]**: Batch operations — perform the same operation on multiple
   vectors/matrices efficiently (amortize overhead, improve cache utilization)
9. Profiling report documenting cache miss rates before and after tiling.
   **V-Cache note**: your 96 MB L3 will mask some cache effects. Try to also
   reason about how your code would perform on a standard 32 MB L3 chip — this
   shows you understand the optimization rather than just observing results on
   favorable hardware.
10. **(Optional exploration)** Prefetching hints: experiment with `_mm_prefetch`
    in your tiled matmul. Benchmark where prefetching helps vs hurts. On modern
    hardware, the hardware prefetcher is usually better — understanding *why*
    manual prefetching often degrades performance (prefetch distance tuning, TLB
    pressure, interference with OoO execution) is the real lesson here.

**Acceptance criteria:**
- SIMD operations produce bit-identical results to scalar versions
- Tiled matmul is measurably faster than naive for matrices >= 256x256
- SBO avoids heap allocation for small vectors (verify with ASan or a custom
  allocator that counts allocations)
- Benchmark results against Eigen/OpenBLAS are documented (you don't need to beat
  them, but understand *why* they're faster where they are)
- **[Quant]**: Pool allocator passes stress tests with zero leaks
- **[MLE]**: Batch dot product is faster than N individual dot products

**Industry relevance:**
- SIMD and cache optimization are the bread and butter of HFT performance engineering.
  Quant dev interviews frequently ask about cache lines, false sharing, and vectorization.
- SBO is a classic interview question ("how does `std::string` avoid heap allocation
  for short strings?") and a practical optimization in hot paths.
- Understanding *why* BLAS is fast (blocking, SIMD, prefetching) is key for both MLE
  (when to use BLAS vs custom kernels) and quant (writing custom fast paths).

---

## Milestone 7: Matrix Decompositions & Solvers (Advanced)

**Learning goals:**
- Numerical linear algebra algorithms
- Numerical stability and pivoting strategies
- Algorithm selection based on matrix properties

**Deliverables:**
1. LU decomposition with partial pivoting
2. Cholesky decomposition (for symmetric positive definite matrices)
3. QR decomposition (Householder reflections)
4. Linear system solver using LU (`Ax = b`)
5. Least-squares solver using QR
6. **[Quant]**: Eigenvalue decomposition (for covariance matrices, PCA in risk models).
   Iterative solvers (Conjugate Gradient for sparse SPD systems).
7. **[MLE]**: SVD (Singular Value Decomposition). Pseudoinverse via SVD.
   Batch linear solves.
8. Benchmark decompositions against Eigen/LAPACK
9. Tests with known matrices (e.g., Hilbert matrix for conditioning tests)

**Acceptance criteria:**
- LU, Cholesky, QR produce correct factorizations (verify by reconstruction)
- Solver produces correct results for well-conditioned systems
- Decompositions handle singular/near-singular matrices gracefully
  (appropriate error reporting, not crashes)
- Benchmarks against Eigen/LAPACK are documented

**Industry relevance:**
- **[Quant]**: Portfolio optimization, risk decomposition, and PCA all rely on
  Cholesky, eigendecomposition, and SVD. These are daily tools in quant finance.
- **[MLE]**: SVD is foundational to dimensionality reduction, recommender systems,
  and model compression. Linear solvers appear everywhere in optimization.

---

## Milestone 8: Parallelism & Concurrency (Advanced)

**Learning goals:**
- `std::thread`, `std::jthread` (C++20)
- Thread pools and task-based parallelism
- Synchronization primitives (mutex, atomic, condition variable)
- Data parallelism patterns
- False sharing and cache-line awareness

**Deliverables:**
1. Thread pool implementation (fixed-size, task queue)
2. Parallel matrix multiplication (tiled + threaded)
3. Parallel element-wise operations
4. **[Quant]**: Lock-free queue (single-producer single-consumer).
   Demonstrate false sharing and its fix with cache-line padding.
   Measure latency (p50, p99, p999) not just throughput.
5. **[MLE]**: Parallel batch operations. Map-reduce pattern for large reductions.
6. Benchmarks: single-threaded vs multi-threaded for various matrix sizes
   (find the crossover point where threading overhead exceeds benefit)
7. Tests verifying correctness under concurrent execution (run with thread sanitizer)

**Acceptance criteria:**
- Thread pool correctly distributes work and joins cleanly on destruction
- Parallel matmul is faster than sequential for matrices >= 512x512
- Thread sanitizer reports zero data races
- **[Quant]**: Lock-free queue works correctly under TSAN
- **[MLE]**: Parallel batch ops scale near-linearly with core count for large inputs

**Industry relevance:**
- **[Quant]**: Lock-free programming and latency measurement are core HFT skills.
  Every HFT interview will probe your understanding of atomics, memory ordering,
  and false sharing.
- **[MLE]**: ML training frameworks parallelize aggressively. Understanding threading
  overhead and parallel patterns is essential for ML infra roles.

---

## Milestone 9: GPU Computing with CUDA (Advanced)

**Learning goals:**
- CUDA programming model (grids, blocks, threads, warps)
- GPU memory hierarchy (global, shared, registers)
- Host-device memory management (explicit, pinned, unified)
- Kernel optimization (coalesced access, occupancy, bank conflicts)
- Asynchronous execution with CUDA streams
- cuBLAS integration

**Deliverables:**
1. CUDA build integration (CMake CUDA support)
2. GPU vector operations (element-wise add, scalar multiply, dot product)
3. GPU matrix multiplication (naive, then shared-memory tiled)
4. Unified API: same user code targets CPU or GPU (runtime or compile-time dispatch)
5. Benchmark: CPU vs GPU for various sizes (find the crossover point)
6. cuBLAS wrapper for matmul — benchmark your kernel vs cuBLAS
7. **CUDA streams and async execution**: Implement a pipeline that uses multiple
   CUDA streams to overlap memory transfer and compute. For example: while
   batch N is computing on the GPU, batch N+1's data is being transferred
   host→device, and batch N-1's results are being transferred device→host.
   Benchmark pipelined vs synchronous execution.
8. **[MLE]**: Custom CUDA kernels for fused operations
   (e.g., `Y = alpha * A * X + beta * Y` — GEMV in one kernel).
   Implement a simple reduction kernel (sum).
9. **[Quant]**: Batched small-matrix operations on GPU
   (many small matmuls in parallel — common in risk computation).
10. Profile with `nsys` / `ncu` (NVIDIA profiling tools)

**Acceptance criteria:**
- GPU operations produce results matching CPU within floating-point tolerance
- Tiled GPU matmul is faster than naive GPU matmul for matrices >= 256x256
- Your tiled kernel achieves >= 50% of cuBLAS performance for 1024x1024 matmul
  (stretch: >= 75%)
- Async pipeline shows measurable throughput improvement over synchronous execution
- Profiling report identifies bottlenecks and documents optimization decisions
- Graceful fallback when no GPU is available

**Industry relevance:**
- **[MLE]**: CUDA is the lingua franca of ML infrastructure. Writing custom CUDA
  kernels is a distinguishing skill for ML infra / MLSys roles at top companies.
  Async stream pipelining is how production ML serving systems (TensorRT, Triton)
  achieve high throughput.
- **[Quant]**: GPU-accelerated risk computation is increasingly common.
  Understanding GPU memory hierarchy applies directly to CPU cache optimization too.
- Your RTX 4090 (Ada Lovelace, SM 8.9) is a serious card — achieving good
  performance on it demonstrates real GPU engineering skill.

---

## Milestone 10: Polish & Open Source Readiness (Novel / OSS)

**Learning goals:**
- API design for public consumption
- Documentation and developer experience
- CI/CD and automated quality gates
- Packaging and distribution

**Deliverables:**
1. Clean, consistent public API with clear naming conventions
2. Comprehensive documentation (API reference + usage guide)
3. CI pipeline (build + test + lint on multiple compilers and platforms)
4. Package distribution setup (chosen package manager)
5. Example programs demonstrating real use cases:
   - **[MLE]**: Linear regression, PCA on a real dataset
   - **[Quant]**: Portfolio optimization, Monte Carlo simulation
6. Performance comparison page: nanomat vs Eigen vs OpenBLAS vs cuBLAS
7. **[MLE]**: N-dimensional Tensor class with basic automatic differentiation
   (forward mode). This is a significant extension — design carefully.
8. **[Quant]**: Sparse matrix support (CSR format) with sparse solvers.
   This is a significant extension — design carefully.
9. `.devcontainer` / `Dockerfile` for reproducible development environment
10. README, CONTRIBUTING guide, LICENSE
11. **(Optional stretch)** Multi-architecture SIMD dispatch: add runtime CPU
    detection (CPUID) and a second SIMD backend (e.g., AVX2-only fallback).
    This is what production libraries like Eigen and MKL do, but it's a
    significant scope addition — only pursue if the core milestones are solid.

**Acceptance criteria:**
- A new user can clone, build, and run examples in < 5 minutes
- CI is green on at least GCC and Clang
- API documentation covers all public types and functions
- At least one non-trivial example program for each track
- **[MLE]**: Autodiff correctly computes gradients for simple expressions
- **[Quant]**: Sparse matrix-vector multiply works and is faster than dense
  for sufficiently sparse inputs

**Industry relevance:**
- Maintaining an open-source C++ project demonstrates software engineering maturity
  beyond just "can write code." It shows API design taste, testing discipline, and
  the ability to ship.
- **[MLE]**: Understanding autodiff internals (even simple forward-mode) gives deep
  insight into PyTorch/JAX — critical for ML infra roles.
- **[Quant]**: Sparse linear algebra is used heavily in large-scale risk systems
  and optimization solvers.

---

## Progress Tracking

| Milestone | Status | Date Started | Date Completed |
|-----------|--------|--------------|----------------|
| 1. Project Setup & Toolchain | Not Started | | |
| 2. Dense Vector | Not Started | | |
| 3. Dense Matrix | Not Started | | |
| 4. Modern C++20 Refinement | Not Started | | |
| 5. Expression Templates | Not Started | | |
| 6. SIMD & Cache Optimization | Not Started | | |
| 7. Decompositions & Solvers | Not Started | | |
| 8. Parallelism & Concurrency | Not Started | | |
| 9. GPU Computing (CUDA) | Not Started | | |
| 10. Polish & OSS Readiness | Not Started | | |
