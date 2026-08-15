# f411_BUTTON_INPUT
# STM32F411 Button Input and LED Control

A simple STM32F411 project demonstrating **register-level GPIO configuration** using C.

The project reads a push button connected to **PA5** and controls an LED connected to **PC13**.

The firmware is built using a **CLI-based development workflow** with ARM GCC, CMake, Ninja, and OpenOCD.

## Hardware

* STM32F411 development board
* Push button
* On-board/external LED
* ST-LINK debugger/programmer
* Jumper wires

## GPIO Configuration

| Function     | GPIO Pin | Configuration               |
| ------------ | -------- | --------------------------- |
| Button input | `PA5`    | Input with internal pull-up |
| LED output   | `PC13`   | GPIO output                 |

### Button

The button is connected to **PA5**.

PA5 is configured as an input with an internal pull-up resistor.

The firmware continuously reads the GPIO input data register:

```c
if (!(GPIOA->IDR & BUTTON))
{
    // Button pressed
}
```

Because the input uses a pull-up, the button is considered pressed when the PA5 input reads `LOW`.

### LED

The LED is connected to **PC13**.

PC13 is configured as a GPIO output and is controlled directly through the GPIO registers.

## Project Structure

```text
F411_BUTTON_INPUT/
│
├── Core/
│   ├── Inc/
│   └── Src/
│
├── Drivers/
│
├── cmake/
│
├── results&images/
│
├── CMakeLists.txt
├── CMakePresets.json
├── F411_BUTTON_CFG.ioc
├── STM32F411xx_FLASH.ld
├── startup_stm32f411xe.s
├── flash_cmds.md
├── .gitignore
└── README.md
```

Generated build files are intentionally excluded from the repository.

## Development Tools

* **Language:** C
* **Target:** STM32F411
* **Compiler:** ARM GNU Toolchain
* **Build System:** CMake
* **Build Tool:** Ninja
* **Programmer/Debugger:** ST-LINK
* **Flashing Tool:** OpenOCD
* **Development Environment:** VS Code + CLI tools

## Build Process

The project follows this workflow:

```text
CMake Configure
      ↓
Compile + Link
      ↓
Generate ELF
      ↓
OpenOCD
      ↓
Flash
      ↓
Verify
      ↓
Reset
```

## Build Instructions

### 1. Go to the project directory

```powershell
cd E:\F411_LED_blink
```

### 2. Check ARM GCC

```powershell
arm-none-eabi-gcc --version
```

### 3. Check CMake

```powershell
cmake --version
```

### 4. Check available CMake presets

```powershell
cmake --list-presets
```

### 5. Configure the Debug build

```powershell
cmake --preset Debug
```

### 6. Build the firmware

```powershell
cmake --build --preset Debug
```

This compiles and links the project and generates the firmware ELF file.

### 7. Find the generated ELF

```powershell
Get-ChildItem -Recurse -Filter *.elf
```

The expected output is similar to:

```text
build/Debug/F411_BUTTON_CFG.elf
```

## Flashing with OpenOCD

### 8. Test the ST-LINK connection

Run:

```powershell
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg
```

If the connection is successful, OpenOCD should detect the STM32F411 target.

Stop OpenOCD with:

```text
Ctrl+C
```

### 9. Flash, verify, reset, and exit

Run:

```powershell
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program build/Debug/F411_BUTTON_CFG.elf verify reset exit"
```

The command performs:

```text
Program
   ↓
Verify
   ↓
Reset
   ↓
Exit
```

## How It Works

The firmware performs the following operations:

1. Configure the required GPIO pins.
2. Configure **PC13** as an output for the LED.
3. Configure **PA5** as an input.
4. Enable the internal pull-up on PA5.
5. Continuously read the PA5 input state.
6. Detect the button press.
7. Control the PC13 LED according to the button state.

The GPIO configuration is performed at the register level rather than through a high-level GPIO API.

## What I Learned

This project helped me understand the basic flow of an embedded firmware project:

* GPIO register configuration
* Input and output modes
* Internal pull-up configuration
* Reading GPIO input registers
* Controlling GPIO outputs
* ARM GCC compilation
* CMake-based builds
* Ninja build workflow
* ELF firmware generation
* ST-LINK communication
* OpenOCD flashing and verification
* Separating source code from generated build artifacts

## Future Improvements

Possible next steps:

* Replace polling with **EXTI interrupts**
* Add software debouncing
* Implement timer-based delays
* Add UART debugging
* Explore STM32 timers
* Add a proper hardware abstraction layer
* Move toward more complex peripheral drivers

## Author

**Karthik**

This project is part of my ongoing learning in **embedded systems, STM32, C programming, and bare-metal development**.
