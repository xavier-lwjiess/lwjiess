cmake_minimum_required(VERSION 3.16)

project(lwjiess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lwjiess
    src/main.cpp
    src/app.cpp
)

target_include_directories(lwjiess PRIVATE include)
