# 1. Go to the STM32 project root
cd E:\F411_LED_blink

# 2. Check ARM GCC
arm-none-eabi-gcc --version

# 3. Check CMake
cmake --version

# 4. Check available CMake presets
cmake --list-presets

# 5. Configure the Debug build
cmake --preset Debug

# 6. Build / compile / link the firmware
cmake --build --preset Debug

# 7. Find the generated ELF
Get-ChildItem -Recurse -Filter *.elf

# 8. Test ST-LINK ↔ STM32 connection
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg

# Stop OpenOCD with Ctrl+C

# 9. Flash + verify + reset + exit
 openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program build/Debug/F411_BUTTON_CFG.elf verify reset exit"



process starts form
cmake --preset Debug
        ↓
Configure

cmake --build --preset Debug
        ↓
Compile + Link → .elf

openocd ... -c "program ..."
        ↓
Flash → Verify → Reset