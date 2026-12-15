
cmake_minimum_required(VERSION 3.20)

project(NetworkThreatDetector LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Main IDS engine and test executable
add_executable(ids_tests
    engine/tests/main.cpp
    engine/src/algorithms/RabinKarp.cpp
    engine/src/detectors/SignatureDetector.cpp
    engine/src/core/DetectionEngine.cpp
)

# Header directories
target_include_directories(ids_tests PRIVATE
    engine/src/algorithms
    engine/src/detectors
    engine/src/models
    engine/src/core
)

# Compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ids_tests PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()
