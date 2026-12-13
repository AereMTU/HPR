cmake_minimum_required(VERSION 3.22)

if(WIN32 AND NOT CMAKE_C_COMPILER AND NOT DEFINED ENV{CC})
    find_program(HOST_C_COMPILER NAMES clang gcc)
    if(HOST_C_COMPILER)
        set(CMAKE_C_COMPILER "${HOST_C_COMPILER}" CACHE FILEPATH "Host C compiler")
    endif()
endif()

project(LVA_FlightControlModule_Host C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

enable_testing()

include("${CMAKE_CURRENT_SOURCE_DIR}/../Firmware/Common/cmake/driver_sources.cmake")

if(WIN32)
    set(FREERTOS_PORT MSVC_MINGW)
    set(FREERTOS_HEAP 4)

    add_library(freertos_config INTERFACE)
    target_include_directories(freertos_config SYSTEM INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}"
    )
    target_compile_definitions(freertos_config INTERFACE
        projCOVERAGE_TEST=0
    )

    add_subdirectory(
        "${CMAKE_CURRENT_SOURCE_DIR}/../Firmware/CM7/RTOS"
        "${CMAKE_CURRENT_BINARY_DIR}/freertos_kernel"
    )
endif()

foreach(core IN ITEMS CM4 CM7)
    string(TOLOWER "${core}" core_lower)
    set(firmware_target "${core_lower}_firmware")
    set(test_target "${core_lower}_firmware_smoke_test")

    add_library(${firmware_target} STATIC
        ../Firmware/${core}/firmware.c
    )
    firmware_add_driver_sources(${firmware_target} host)
    firmware_add_lib_sources(${firmware_target} host)
    firmware_set_platform(${firmware_target} host PUBLIC)
    if(TARGET freertos_kernel)
        target_link_libraries(${firmware_target} PUBLIC freertos_kernel)
    endif()

    target_include_directories(${firmware_target} PUBLIC
        ../Firmware/${core}
        ../Firmware/Common
    )

    add_executable(${test_target}
        firmware_smoke_test.c
    )
    target_link_libraries(${test_target} PRIVATE ${firmware_target})
    add_test(NAME ${test_target} COMMAND ${test_target})
endforeach()
