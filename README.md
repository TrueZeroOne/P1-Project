# P1-Project-01
Simulation of the spread of an SIS (Susceptible–Infectious–Susceptible) disease written in C.
The simulation takes into account the contacts per person,
as well as the transmission and recovery rate of the disease, meaning the probability for each to happen at every time step.
It likewise enables configuration of some preventative measures, by changing the transmission rate or contacts per person.

The simulation allows for user input to change all the parameters, with some limitations and safeguards to make sure the simulation runs smoothly.
Changing the parameters, specifically the amount of people greatly affects how quickly the simulation runs.
Running the simulation with 6 000 000 people each with 14 contacts at 30 steps takes about a minute on relatively modern hardware (2026).

## Project Structure
```
P1-Project-01/
├── CMakeLists.txt              # Root CMake configuration
├── README.md                   # Project documentation
└── src/
    ├── CMakeLists.txt              # Source directory CMake configuration
    ├── main.c                      # Entry point; initializes standard settings and runs the simulation
    ├── defines.c / .h              # Global constants, macros, utility functions and data structures
    ├── contactCreation.c / .h      # Contact generation logic
    ├── infectionSpread.c / .h      # Transmission and progression algorithms
    ├── preventativeMeasures.c / .h # Vaccination, Masks and Handwashing logic
    └── userInput.c / .h            # User input and input validation
```

---

## Building the Project

This project uses **CMake** (version 3.14 or higher) for cross-platform compilation. Follow the instructions below for your specific operating system.

### 1. Linux

#### Prerequisites

* A C compiler (GCC or Clang) and build tool (Make or Ninja)
* CMake (3.14+)

On Ubuntu/Debian, you can install them with:
```bash
sudo apt update
sudo apt install build-essential cmake
```

#### Compile
1. Open a terminal and navigate to the project root directory (`P1-Project-01/`).
2. Create a build directory and compile the source code:
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

---

### 2. macOS

#### Prerequisites
* Xcode Command Line Tools (provides a C compiler and Make)
* CMake (3.14+) via [Homebrew](https://brew.sh/)

```bash
xcode-select --install
brew install cmake
```

#### Compile
1. Open Terminal and navigate to the project root directory (`P1-Project-01/`).
2. Create a build directory and generate the build files:
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

---

### 3. Windows

#### Option A: Using MinGW-w64

##### Prerequisites
* Install [MinGW-w64](https://www.mingw-w64.org/) and [CMake](https://cmake.org/download/), ensuring both are added to your system `PATH`.

##### Compile
1. Open Command Prompt or PowerShell and navigate to the `P1-Project-01/` directory.
2. Run the following commands:
   ```cmd
   mkdir build
   cd build
   cmake -G "MinGW Makefiles" ..
   mingw32-make
   ```

#### Option B: Using CLion (Build and run)

##### Prerequisites
* **CLion** installed with a configured C toolchain (such as CLion's **Bundled MinGW**; CMake and Ninja are bundled with CLion).

##### Compile and Run

1. **Open Project:** Launch CLion, select **File > Open**, and choose the root directory containing `CMakeLists.txt`.
2. **Check Toolchain:** Go to **File > Settings > Build, Execution, Deployment > Toolchains** and confirm **Bundled MinGW** (or **Visual Studio**) is active.
3. **Select Target:** Wait for CMake to finish loading, then select **`P1-Project-01`** from the Run/Debug configuration dropdown in the top-right toolbar.
4. **Configure Console (Recommended):** Open **Edit Configurations...** from the target dropdown and enable **Emulate terminal in the output console** (or **Run in external console**) so the UTF-8 box-drawing tables and ANSI colors render properly.
5. **Build & Run:** Press `Ctrl+F9` to build the project, then press `Shift+F10` (or click the green **Run** button) to launch the simulation.

---

## Running the Simulation

Once compiled, the executable will be located inside the `build/` or CLion `cmake-build-debug/` directory.

### Linux & macOS

From inside the `build/` directory:
```bash
./P1-Project-01
```

### Windows

From inside the `build/` or CLion `cmake-build-debug/` directory:

* **If built with MinGW:**
  ```cmd
  P1-Project-01.exe
  ```
* **If using CLion**

  Handled directly inside CLion (see Compile and Run).
  Or find the `cmake-build-debug/` directory where it will be found as `P1-Project-01.exe`.

## Usage

1. Launch the executable via your terminal or command prompt.
2. Follow the on-screen prompts (`userInput`) to configure your simulation parameters (such as population size, contact rates, infection probability, and active preventative measures).
3. Review the simulation output generated in the console.