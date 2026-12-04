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
## Prerequisites

To compile and run this project, ensure you have the following installed on your system:
* **CMake** (version 3.14 or higher recommended)
* **A C Compiler** (`GCC`, `Clang`, or `MSVC`)
* **Build Tool** (`Make`, `Ninja`, or `Visual Studio`)

---

## Building the Project

This project uses **CMake** for cross-platform compilation. Follow the instructions below for your specific operating system.

### 1. Linux

#### Install Prerequisites (Ubuntu/Debian example)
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

#### Install Prerequisites
Ensure Xcode Command Line Tools and CMake (via [Homebrew](https://brew.sh/)) are installed:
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

#### Option A: Using Visual Studio (MSVC)
1. Install [Visual Studio](https://visualstudio.microsoft.com/) with the **"Desktop development with C++"** workload (this includes CMake and the MSVC C compiler).
2. Open **Developer Command Prompt for VS** and navigate to the `P1-Project-01/` directory.
3. Run the following commands:
   ```cmd
   mkdir build
   cd build
   cmake ..
   cmake --build . --config Release
   ```

#### Option B: Using MinGW-w64
1. Install [MinGW-w64](https://www.mingw-w64.org/) and [CMake](https://cmake.org/download/), ensuring both are added to your system `PATH`.
2. Open Command Prompt or PowerShell and navigate to the `P1-Project-01/` directory.
3. Run the following commands:
   ```cmd
   mkdir build
   cd build
   cmake -G "MinGW Makefiles" ..
   mingw32-make
   ```

#### Option C: Using CLion (Build and run)

1. **Open Project:** Launch CLion, select **File > Open**, and choose the root directory containing `CMakeLists.txt`.
2. **Check Toolchain:** Go to **File > Settings > Build, Execution, Deployment > Toolchains** and confirm **Bundled MinGW** (or **Visual Studio**) is active.
3. **Select Target:** Wait for CMake to finish loading, then select **`P1-Project-01`** from the Run/Debug configuration dropdown in the top-right toolbar.
4. **Configure Console (Recommended):** Open **Edit Configurations...** from the target dropdown and enable **Emulate terminal in the output console** (or **Run in external console**) so the UTF-8 box-drawing tables and ANSI colors render properly.
5. **Build & Run:** Press `Ctrl+F9` to build the project, then press `Shift+F10` (or click the green **Run** button) to launch the simulation.

---

## Running the Simulation

Once compiled, the executable will be located inside the `build/` directory

### Linux & macOS

From inside the `build/` directory:
```bash
./P1-Project-01
```

### Windows

From inside the `build/` directory:

* **If built with MSVC (Release mode):**
  ```cmd
  Release\P1-Project-01.exe
  ```
* **If built with MinGW:**
  ```cmd
  P1-Project-01.exe
  ```
## Usage

1. Launch the executable via your terminal or command prompt.
2. Follow the on-screen prompts (`userInput`) to configure your simulation parameters (such as population size, contact rates, infection probability, and active preventative measures).
3. Review the simulation output generated in the console.