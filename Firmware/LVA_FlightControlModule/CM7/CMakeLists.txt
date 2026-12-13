cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Compiler options
set(STM32_MCU_FLAGS  "-mcpu=cortex-m7 -mfpu=fpv5-d16 -mfloat-abi=hard " )

#Linker options
set(STM32_LINKER_SCRIPT stm32h755xx_flash_CM7.ld)
set(STM32_LINKER_OPTION  )

# Set the project name
set(CMAKE_PROJECT_NAME LVA_FlightControlModule_CM7)
project(${CMAKE_PROJECT_NAME})

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Include mx-generated
include("mx-generated.cmake")

include("${CMAKE_CURRENT_SOURCE_DIR}/../Firmware/Common/cmake/driver_sources.cmake")

set(FREERTOS_PORT GCC_ARM_CM7)
set(FREERTOS_HEAP 4)

add_library(freertos_config INTERFACE)
target_include_directories(freertos_config SYSTEM INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/Inc"
)
target_compile_definitions(freertos_config INTERFACE
    projCOVERAGE_TEST=0
)
target_link_libraries(freertos_config INTERFACE stm32cubemx)

add_subdirectory(
    "${CMAKE_CURRENT_SOURCE_DIR}/../Firmware/CM7/RTOS"
    "${CMAKE_CURRENT_BINARY_DIR}/freertos_kernel"
)

firmware_set_platform(${CMAKE_PROJECT_NAME} stm32 PRIVATE)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    FIRMWARE_USE_FREERTOS=1
)

target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    ../Firmware/CM7/firmware.c
)
firmware_add_driver_sources(${CMAKE_PROJECT_NAME} stm32)
firmware_add_lib_sources(${CMAKE_PROJECT_NAME})
target_link_libraries(${CMAKE_PROJECT_NAME} freertos_kernel)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    ../Firmware/CM7
    ../Firmware/Common
)

# In order to use CMake for cross-compiling
set(CMAKE_CXX_COMPILER_FORCED "true")

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined libraries
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Validate that STM32CubeMX code is compatible with C standard
if((CMAKE_C_STANDARD EQUAL 90) OR (CMAKE_C_STANDARD EQUAL 99))
    message(ERROR "Generated code requires C11 or higher")
endif()









