cmake_minimum_required(VERSION 3.22)

if(WIN32 AND NOT CMAKE_C_COMPILER AND NOT DEFINED ENV{CC})
    find_program(HOST_C_COMPILER NAMES cl clang-cl clang gcc cc)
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
    set(test_firmware_target "${core_lower}_firmware_test")
    set(runtime_firmware_target "${core_lower}_firmware_runtime")
    set(test_target "${core_lower}_firmware_smoke_test")
    set(host_target "${core_lower}_firmware_host")

    foreach(build_kind IN ITEMS test runtime)
        if(build_kind STREQUAL "test")
            set(firmware_target "${test_firmware_target}")
            set(smoke_test_value 1)
        else()
            set(firmware_target "${runtime_firmware_target}")
            set(smoke_test_value 0)
        endif()

        add_library(${firmware_target} STATIC
            ../Firmware/${core}/firmware.c
            ../Firmware/CM7/init/init_periph.c
        )
        firmware_add_driver_sources(${firmware_target} host)
        firmware_set_platform(${firmware_target} host PUBLIC)
        target_compile_definitions(${firmware_target} PUBLIC SMOKE_TEST=${smoke_test_value})
        target_include_directories(${firmware_target} PUBLIC
            ../Firmware/${core}
            ../Firmware/CM7/init
            ../Firmware/Common
        )
    endforeach()

    add_executable(${test_target}
        firmware_smoke_test.c
    )
    target_link_libraries(${test_target} PRIVATE ${test_firmware_target})
    add_test(NAME ${test_target} COMMAND ${test_target})

    # The smoke test remains a test target; this executable is the interactive
    # host runner for the same core-specific firmware and host drivers.
    add_executable(${host_target} firmware_host_main.c)
    set_target_properties(${host_target} PROPERTIES OUTPUT_NAME "${core_lower}_firmware")
    target_link_libraries(${host_target} PRIVATE ${runtime_firmware_target})
endforeach()
