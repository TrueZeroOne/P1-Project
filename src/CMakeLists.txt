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

#####  math doesn't get used yet  #####

#target_link_libraries(contactCreation m)
#target_link_libraries(infectionSpread m)
#target_link_libraries(defines m)

add_executable(P1_Project main.c)
target_link_libraries(P1_Project infectionSpread contactCreation defines userInput preventativeMeasures)

##Are the two lines below used? And for what? ##
add_executable(yf main.c infectionSpread.c)
target_link_libraries(yf PRIVATE contactCreation)
