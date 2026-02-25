find_package(benchmark REQUIRED)
find_package(Threads REQUIRED)

add_executable(bench_nanomat bench_hello_world.cpp)

target_link_libraries(bench_nanomat
    PRIVATE
        nanomat
        benchmark::benchmark
        Threads::Threads
)