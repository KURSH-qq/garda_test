cmake_minimum_required(VERSION 3.10)
project(HttpEchoServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")

add_executable(http_server src/http_server.cpp)
target_compile_options(http_server PRIVATE -Wall -Wextra)

