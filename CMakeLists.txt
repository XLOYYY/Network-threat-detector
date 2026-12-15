
cmake_minimum_required(VERSION 3.20)

project(NetworkThreatDetector LANGUAGES CXX)

find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Main IDS engine and test executable
add_executable(ids_tests
    engine/tests/main.cpp
    engine/src/algorithms/RabinKarp.cpp
    engine/src/detectors/SignatureDetector.cpp
    engine/src/core/DetectionEngine.cpp
    engine/src/network/IncidentSender.cpp
    engine/src/algorithms/HashTable.cpp
)

# Header directories
target_include_directories(ids_tests PRIVATE
    engine/src/algorithms
    engine/src/detectors
    engine/src/models
    engine/src/core
)

target_link_libraries(ids_tests
    PRIVATE
    CURL::libcurl
    nlohmann_json::nlohmann_json
)

add_executable(ids_integration
    engine/tests/integration.cpp
    engine/src/algorithms/RabinKarp.cpp
    engine/src/detectors/SignatureDetector.cpp
    engine/src/core/DetectionEngine.cpp
    engine/src/network/IncidentSender.cpp
    engine/src/algorithms/HashTable.cpp
)

target_include_directories(ids_integration PRIVATE
    engine/src/algorithms
    engine/src/detectors
    engine/src/models
    engine/src/core
    engine/src/network
)

target_link_libraries(ids_integration
    PRIVATE
    CURL::libcurl
    nlohmann_json::nlohmann_json
)

# Compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ids_tests PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()


add_executable(ids_cli
    engine/src/main.cpp
    engine/src/algorithms/RabinKarp.cpp
    engine/src/detectors/SignatureDetector.cpp
    engine/src/core/DetectionEngine.cpp
    engine/src/network/IncidentSender.cpp
    engine/src/algorithms/HashTable.cpp
)

target_include_directories(ids_cli PRIVATE
    engine/src/algorithms
    engine/src/detectors
    engine/src/models
    engine/src/core
    engine/src/network
)

target_link_libraries(ids_cli PRIVATE
    CURL::libcurl
    nlohmann_json::nlohmann_json
)
