# P1-Project
Simulation of the spread of an SIS disease written in C.
The simulation takes into account the amount of contacts for each person, 
as well as the general properties of the disease (transmission and recovery rate).
It likewise enables configuration of some preventative measure, by changing the transmission rate or contacts per person.

The simulation allows for user input to change all the parameters, with some limitations and safeguards to make sure the simulation runs smoothly.
Changing the parameters of specifically the amount of people greatly affects how quickly the simulations runs. 
Running the simulation with 6 000 000 people each with 14 contacts takes about a minute.

## Project Structure
```
P1-Project-01/
├── CMakeLists.txt              # Root CMake configuration
├── README.md                   # Project documentation
└── src/
    ├── CMakeLists.txt              # Source directory CMake configuration
    ├── main.c                      # Standard settings and runs different functions
    ├── defines.c / .h              # Global constants, macros, utility functions and data structures
    ├── contactCreation.c / .h      # Contact generation logic
    ├── infectionSpread.c / .h      # Transmission and progression algorithms
    ├── preventativeMeasures.c / .h # Vaccination, Masks and handwashing logic
    └── userInput.c / .h            # User input and validation hereof
```
