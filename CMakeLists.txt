cmake_minimum_required(VERSION 3.20)

project(ClaudeCode)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(cpr CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(ClaudeCode
    src/main.cpp
)

target_link_libraries(ClaudeCode PRIVATE
    cpr::cpr
    nlohmann_json::nlohmann_json
)