add_library(infectionSpread infectionSpread.c)
add_library(matrixOps matrixOps.c infectionSpread.c)
add_library(contactCreation contactCreation.c)

target_include_directories(matrixOps PUBLIC .)
target_include_directories(contactCreation PUBLIC .)
target_include_directories(infectionSpread PUBLIC .)

#####  math doesn't get used yet  #####

#target_link_libraries(matrixOps m)
#target_link_libraries(contactCreation m)
#target_link_libraries(infectionSpread m)

add_executable(P1_Project main.c)
target_link_libraries(P1_Project infectionSpread matrixOps contactCreation)
