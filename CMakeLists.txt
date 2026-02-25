cmake_minimum_required(VERSION 3.20...4.2)
project(nanomat CXX)

# Global Settings
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Options
if(DEFINED ENV{USE_ASAN})
    set(USE_ASAN $ENV{USE_ASAN} CACHE BOOL "Force ASan from environment" FORCE)
endif()
if(DEFINED ENV{USE_UBSAN})
    set(USE_UBSAN $ENV{USE_UBSAN} CACHE BOOL "Force UBSan from environment" FORCE)
endif()

option(BUILD_BENCHMARKS "Build benchmarks" ON)
option(RUN_CLANG_TIDY "Enable static analysis with clang-tidy" OFF)
option(USE_ASAN "Enable Address Sanitizer" OFF)
option(USE_UBSAN "Enable Undefined Behavior Sanitizer" OFF)

if(RUN_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES clang-tidy)
    if(CLANG_TIDY_EXE)
        message(STATUS "clang-tidy found: ${CLANG_TIDY_EXE}")
        # This triggers clang-tidy on every build
        set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE};--config-file=${CMAKE_SOURCE_DIR}/.clang-tidy")
    else()
        message(WARNING "clang-tidy not found!")
    endif()
else()
    message(STATUS "clang-tidy: DISABLED")
    unset(CMAKE_CXX_CLANG_TIDY CACHE)
endif()

# Define interface library
add_library(nanomat INTERFACE)
target_include_directories(nanomat INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Compiler flags
set(RELEASE_FLAGS "-O3" "-DNDEBUG")
set(DEBUG_FLAGS "-g" "-O0" "-Wall" "-Wextra" "-Wpedantic" "-Werror")

target_compile_options(nanomat INTERFACE
    $<$<CONFIG:Release>:${RELEASE_FLAGS}>
    $<$<CONFIG:Debug>:${DEBUG_FLAGS}>
)

if(USE_ASAN)
    message(STATUS "Building with Address Sanitizer")
    target_compile_options(nanomat INTERFACE -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(nanomat INTERFACE -fsanitize=address)

    target_compile_definitions(nanomat INTERFACE NANOMAT_USE_ASAN)
endif()

if(USE_UBSAN)
    message(STATUS "Building with Undefined Behaviour Sanitizer")
    target_compile_options(nanomat INTERFACE -fsanitize=undefined -fno-omit-frame-pointer -fno-sanitize-recover=all)
    target_link_options(nanomat INTERFACE -fsanitize=undefined)

    target_compile_definitions(nanomat INTERFACE NANOMAT_USE_UBSAN)
endif()

# Test and Subdirectories
enable_testing()
add_subdirectory(tests)

if(BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()

# Run clang-format formatter
find_program(CLANG_FORMAT_EXE NAMES clang-format)
if(CLANG_FORMAT_EXE)
    # Find all source files in the project
    file(GLOB_RECURSE ALL_SOURCE_FILES 
        "${CMAKE_SOURCE_DIR}/*.cpp" 
        "${CMAKE_SOURCE_DIR}/*.hpp" 
        "${CMAKE_SOURCE_DIR}/*.h" 
        "${CMAKE_SOURCE_DIR}/*.cc"
    )

    add_custom_target(format
        COMMAND ${CLANG_FORMAT_EXE} -i ${ALL_SOURCE_FILES}
        COMMENT "Formatting all source files with clang-format..."
    )
endif()