cmake_minimum_required(VERSION 3.24)
project(exchnage LANGUAGES CXX)
include(FetchContent)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake")
include(Dependencies)

add_library(exchange_project INTERFACE)

target_include_directories(
    exchange_project
    Interface
     "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_compile_features(exchange_project INTERFACE cxx_std_20)

target_compile_options(
    exchange_project
    INTERFACE
       -Wall
       -Wextra
       -Wpedantic
       -fno-exceptions
)