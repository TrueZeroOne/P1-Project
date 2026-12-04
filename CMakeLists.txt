cmake_minimum_required(VERSION 3.14)
project(P1-Project-01 C)
set(CMAKE_C_STANDARD 11)

add_subdirectory(src)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})