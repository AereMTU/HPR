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
