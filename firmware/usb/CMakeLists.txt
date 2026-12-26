cmake_minimum_required(VERSION 3.24)

# Set Cross-Compiler path
set(CMAKE_C_COMPILER arm-none-eabi-gcc)

# Set system name to indicate this is baremetal
set(CMAKE_SYSTEM_NAME Generic)

# Cross-Compliation for bare-metal ARM MCUs needs a linker script. CMake's `try_compile()` does not
# have a linker script. Change the try compile type to STATIC_LIBRARY to avoid the linker.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

project(WavBradUsb LANGUAGES C)

add_executable(WavBradUsb main.c)

target_compile_options(WavBradUsb PRIVATE -mcpu=cortex-m0 -mthumb -ffunction-sections -fdata-sections -Wall -Wextra -Werror)