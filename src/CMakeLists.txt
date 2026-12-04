add_library(infectionSpread infectionSpread.c)
add_library(contactCreation contactCreation.c)
add_library(preventativeMeasures preventativeMeasures.c)
add_library(defines defines.c)
add_library(userInput userInput.c)

target_include_directories(contactCreation PUBLIC .)
target_include_directories(defines PUBLIC .)
target_include_directories(infectionSpread PUBLIC .)
target_include_directories(userInput PUBLIC .)
target_include_directories(preventativeMeasures PUBLIC .)

add_executable(P1-Project-01 main.c)
target_link_libraries(P1-Project-01 infectionSpread contactCreation defines userInput preventativeMeasures)
