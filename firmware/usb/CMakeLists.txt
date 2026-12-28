cmake_minimum_required(VERSION 3.24)

# Set Cross-Compiler path
set(CMAKE_C_COMPILER arm-none-eabi-gcc)

# Set system name to indicate this is baremetal
set(CMAKE_SYSTEM_NAME Generic)

# Cross-Compliation for bare-metal ARM MCUs needs a linker script. CMake's `try_compile()` does not
# have a linker script. Change the try compile type to STATIC_LIBRARY to avoid the linker.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Set linker script
set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/stm32f042f6.ld)

# Export compile commands in a json file for IDEs.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(WavBradUsb LANGUAGES C ASM)

# Fetch CMSIS Core and Device Headers as well as basic initialization code.
include(FetchContent)

FetchContent_Declare(cmsis_core
    GIT_REPOSITORY https://github.com/ARM-software/CMSIS_6.git
    GIT_TAG        v6.2.0
    GIT_SHALLOW    TRUE
)

FetchContent_Declare(cmsis_device_f0
    GIT_REPOSITORY https://github.com/STMicroelectronics/cmsis-device-f0.git
    GIT_TAG        v2.3.7
    GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(cmsis_core cmsis_device_f0)

# Define sources to build for our executable image.
add_executable(WavBradUsb
    main.c
    ${cmsis_device_f0_SOURCE_DIR}/Source/Templates/gcc/startup_stm32f042x6.s
    ${cmsis_device_f0_SOURCE_DIR}/Source/Templates/system_stm32f0xx.c
)

# Also track linker file changes
set_property(TARGET WavBradUsb APPEND PROPERTY LINK_DEPENDS ${LINKER_SCRIPT})

# Add include directories
target_include_directories(WavBradUsb PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../protocol
    ${cmsis_core_SOURCE_DIR}/CMSIS/Core/Include
    ${cmsis_device_f0_SOURCE_DIR}/Include
)

# Add C_DEFINEs
target_compile_definitions(WavBradUsb PRIVATE STM32F042x6)

# Set compiler flags
target_compile_options(WavBradUsb PRIVATE
    -mcpu=cortex-m0
    -mthumb
    -ffunction-sections
    -fdata-sections
    -Wall
    -Wextra
    -Werror
    -Os
    -g
)

# Set linker flags
target_link_options(WavBradUsb PRIVATE
    -mcpu=cortex-m0
    -mthumb
    -nostartfiles
    -Wl,--gc-sections
    -Wl,--orphan-handling=warn
    -Wl,--fatal-warnings
    -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/WavBradUsb.map
    -T${LINKER_SCRIPT}
)
