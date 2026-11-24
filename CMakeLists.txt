cmake_minimum_required(VERSION 4.1.2)
project(P1_Project C)
set(CMAKE_C_STANDARD 11)

# Include dependencies
include(cmake/mtest.cmake)

add_subdirectory(src)
enable_testing()
add_subdirectory(test)
