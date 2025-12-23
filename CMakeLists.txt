cmake_minimum_required(VERSION 3.10)
project(calculator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")

include_directories(include)

set(SOURCES
    main.cpp
    src/token.cpp
    src/parser.cpp
    src/simple_calculator.cpp
)

add_executable(calculator ${SOURCES})
