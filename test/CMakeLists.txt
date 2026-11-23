
add_executable(testSimulation testSimulation.c
        ../src/infectionSpread.cpp
        ../src/infectionSpread.h)
target_link_libraries(testSimulation matrixOps mtest)

# Add test cases to CTest (our test framework has a nice macro for that).
discover_tests(testSimulation)
