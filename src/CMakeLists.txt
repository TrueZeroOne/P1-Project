
add_library(matrixOps matrixOps.c
        infectionSpread.cpp
        infectionSpread.h)
target_link_libraries(matrixOps m)
add_library(contactCreation contactCreation.c
        infectionSpread.cpp
        infectionSpread.h)
target_link_libraries(contactCreation m)

#includes all .h files too
target_include_directories(matrixOps PUBLIC .)
target_include_directories(contactCreation PUBLIC .)

add_executable(P1_Project main.c
        infectionSpread.cpp
        infectionSpread.h)
target_link_libraries(P1_Project matrixOps)
target_link_libraries(P1_Project contactCreation)
