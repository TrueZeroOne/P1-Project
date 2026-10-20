cmake_minimum_required(VERSION 4.3)
project(P1_Project C)
set(CMAKE_C_STANDARD 11)


add_executable(P1_Project main.c
        matrixOps.c
        matrixOps.h
        defines.h)
