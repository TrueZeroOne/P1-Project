
add_library(matrixOps matrixOps.c)
target_link_libraries(matrixOps m)

#includes all .h files too
target_include_directories(matrixOps PUBLIC .)

add_executable(P1_Project main.c)
target_link_libraries(P1_Project matrixOps)