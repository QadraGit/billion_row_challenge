cmake_minimum_required(VERSION 3.28)
project(OneBillionRowChallenge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enforce strict compiler warnings and maximum optimization
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -ffast-math -march=native -Wall -Wextra -Wpedantic -Werror -Wno-maybe-uninitialized -Wno-uninitialized -fno-ipa-modref")

# --- Generator Executable ---
add_executable(gen generator/main.cpp)
target_sources(gen
    PUBLIC
        FILE_SET CXX_MODULES FILES
        common/stations.cppm
        generator/xoshiro.cppm
        generator/generator.cppm
)

# --- Solver Executable ---
# Requires pthread and TBB (Threading Building Blocks) on some systems for std::execution
find_package(Threads REQUIRED)

add_executable(brc solver/main.cpp solver/engine.cpp)
target_sources(brc
    PUBLIC
        FILE_SET CXX_MODULES FILES
        solver/mmap_file.cppm
        solver/aggregator.cppm
        solver/engine.cppm
)
target_link_libraries(brc PRIVATE Threads::Threads)
# Note: On GCC/Clang, you may need to link TBB for parallel algorithms: target_link_libraries(brc PRIVATE tbb)
