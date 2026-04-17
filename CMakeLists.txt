cmake_minimum_required(VERSION 3.14)
project(metal-metrics CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable strong optimizations
if(MSVC)
    add_compile_options(/O2 /Ob2 /Oi /Ot /Oy /GL /wd4244 /wd4267)
else()
    add_compile_options(-O3 -march=native -ffast-math)
endif()

# Fetch Google Benchmark
include(FetchContent)
FetchContent_Declare(
  benchmark
  GIT_REPOSITORY https://github.com/google/benchmark.git
  GIT_TAG        v1.8.3
)
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "Disable benchmark testing" FORCE)
set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "Disable benchmark install" FORCE)
FetchContent_MakeAvailable(benchmark)

# Source files
set(SOURCES
    src/main.cpp
    src/cache_locality.cpp
    src/branch_prediction.cpp
    src/memory_allocation.cpp
    src/polymorphism.cpp
    src/string_processing.cpp
)

# Executable
add_executable(metal_metrics ${SOURCES})

# Link Google Benchmark
target_link_libraries(metal_metrics PRIVATE benchmark::benchmark benchmark::benchmark_main)

# Threads dependency (often needed by Google Benchmark)
find_package(Threads REQUIRED)
target_link_libraries(metal_metrics PRIVATE Threads::Threads)
