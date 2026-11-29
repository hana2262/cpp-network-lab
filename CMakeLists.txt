cmake_minimum_required(VERSION 3.20)
project(cpp_network_lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(echo_server src/server.cpp src/util.cpp)
add_executable(echo_client src/client.cpp src/util.cpp)

target_compile_options(echo_server PRIVATE -Wall -Wextra -Wpedantic)
target_compile_options(echo_client PRIVATE -Wall -Wextra -Wpedantic)
