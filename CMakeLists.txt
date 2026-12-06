cmake_minimum_required(VERSION 3.20)

set(CMAKE_TOOLCHAIN_FILE
    "${CMAKE_CURRENT_SOURCE_DIR}/Components/AVR-CMSIS/toolchain/avr-toolchain.cmake"
    CACHE FILEPATH "AVR GCC toolchain file")

project(Arduino-Modbus VERSION 2.0 LANGUAGES C CXX ASM)

set(TARGET "Arduino_uno" CACHE STRING "Driver target to build")
set(TARGET_CHIP "Atmega328p" CACHE STRING "AVR chip to build")

add_subdirectory(Components)

add_executable(Modbus
    main.c
)

target_link_libraries(Modbus PRIVATE
    CMSIS
    DRIVER
    RegisterMonitor_lib
)

set_target_properties(Modbus PROPERTIES SUFFIX ".elf")

target_link_options(Modbus PRIVATE
    "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/Modbus.map"
)

add_custom_command(
    TARGET Modbus POST_BUILD
    COMMAND "${CMAKE_OBJCOPY}" -R .eeprom -O ihex
            "$<TARGET_FILE:Modbus>"
            "${CMAKE_CURRENT_BINARY_DIR}/Modbus.hex"
    BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/Modbus.hex"
    VERBATIM
)