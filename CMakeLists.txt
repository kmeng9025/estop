# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")
set(PICO_EXTRAS_PATH ${USERHOME}/.pico-sdk/pico-extras)

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)


include(pico_extras_import.cmake)

project(estop C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(estop 
    estop.cpp
    LoRa-RP2040.cpp
    Print.cpp
    WS2812.cpp)

    

pico_set_program_name(estop "estop")
pico_set_program_version(estop "0.1")

# Generate PIO header
pico_generate_pio_header(estop ${CMAKE_CURRENT_LIST_DIR}/blink.pio)
# pico_generate_pio_header(estop ${CMAKE_CURRENT_LIST_DIR}/ws2812byte.pio)
pico_generate_pio_header(estop ${CMAKE_CURRENT_LIST_DIR}/WS2812.pio)


# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(estop 1)
pico_enable_stdio_usb(estop 1)


# Add the standard library to the build
target_link_libraries(estop
        pico_stdlib
        hardware_rosc
        hardware_sleep
        hardware_adc
        hardware_pio
        )

# Add the standard include files to the build
target_include_directories(estop PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

# Add any user requested libraries
target_link_libraries(estop 
        hardware_spi
        hardware_pio
        )

target_compile_definitions(estop PRIVATE
    PICO_DEFAULT_UART=1
    PICO_DEFAULT_UART_TX_PIN=4
    PICO_DEFAULT_UART_RX_PIN=5
)

pico_add_extra_outputs(estop)

