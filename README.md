# STM32 Embedded UART Demo

A minimal embedded project built with **STM32 HAL**, demonstrating UART communication, GPIO LED toggling, and interaction with a Windows host via TCP.  

This repository is intended as a project for resume purposes to demonstrate embedded development skills and basic host communication testing.

## Features

- **UART output** from STM32, printing messages like `Iteration #N: LED ON/OFF`  
- **LED toggling** using GPIO with a simple counter  
- **Host-side example** to receive UART messages over TCP  
- Tested in **Renode** simulation  

## Tech Stack

- **C++17** for both embedded and host code  
- **STM32 HAL** for peripheral drivers  
- **STM32CubeMX** for generating basic configuration
- **CMake + Ninja** for build system  
- **Renode** for hardware simulation (no physical device required)  
- **Windows TCP sockets** for host testing  

## Building

All build commands are provided in `build_commands.txt` (both for STM32 core and Windows host).  

### STM32 Core

1. Configure CMake for ARM toolchain (run from the root folder of the project):  
```bash
cmake -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE="./gcc-arm-none-eabi.cmake" -DCMAKE_BUILD_TYPE=DEbug -DCMAKE_EXPORT_COMPILE_COMMANDS=true
```
Important: you need to have arm gcc installed

2. Build the project:
```bash
cmake --build build
```

### Host Example (Windows)

The host is an example only, demonstrating how to receive UART messages from STM32 over TCP.

1. Configure CMake for host sub-project **with a native Windows compiler** (MSVC or MinGW), e.g.:  
```bash
cd host
cmake -B build
```

2. Build the project:
```
cmake --build build
```

## Running in Renode

All Renode commands are listed in `renode_commands.txt`.  

1. Start Renode.
2. Execute the commands from the file, making sure to update paths to match your repository location.
3. Ensure that the messages appear in the Renode analyzer window.
4. Launch the host terminal that would be recieving messages from TCP port set in Renode (I used 3456).
5. Output in the terminal should match the output of the Renode analyzer.

## Structure

- `drivers/` - headers and include files for the board itself and for HAL, including startup script
- `core/inc/` - header files for configuration and main function
- `core/src/` - source files for configuration and main function
- `core/gpio/` - GPIO wrapper interface and it's realization for STM32
- `core/uart/` - UART wrapper interface and it's realization for STM32
- `host/` - Windows host example (TCP client to read messages)  
- `build_commands.txt` - all build commands  
- `renode_commands.txt` - commands to load and test in Renode
- `Makefile` - for `make` if you're using it, took it from one guide on the STM32 projects made using CMake