
add_library(matrixOps matrixOps.c)
target_link_libraries(matrixOps m)
add_library(contactCreation contactCreation.c)
target_link_libraries(contactCreation m)
add_library(defines defines.c)
target_link_libraries(defines m)

#includes all .h files too
target_include_directories(matrixOps PUBLIC .)
target_include_directories(contactCreation PUBLIC .)
target_include_directories(defines PUBLIC .)

add_executable(P1_Project main.c)
target_link_libraries(P1_Project matrixOps)
target_link_libraries(P1_Project contactCreation)
target_link_libraries(P1_Project defines)