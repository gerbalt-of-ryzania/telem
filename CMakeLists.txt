cmake_minimum_required(VERSION 3.16)

project(telemetry_gateway LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)

FetchContent_MakeAvailable(nlohmann_json)

add_executable(telemetry_gateway
    src/main.cpp
)

target_link_libraries(telemetry_gateway
    PRIVATE nlohmann_json::nlohmann_json
)
