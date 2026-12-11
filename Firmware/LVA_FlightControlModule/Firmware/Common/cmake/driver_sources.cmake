function(firmware_set_platform target platform visibility)
    if(NOT platform STREQUAL "host" AND NOT platform STREQUAL "stm32")
        message(FATAL_ERROR "Unsupported firmware platform: ${platform}")
    endif()

    string(TOUPPER "${platform}" platform_upper)
    target_compile_definitions(${target} ${visibility}
        FIRMWARE_PLATFORM_${platform_upper}=1
        $<$<CONFIG:Debug>:FIRMWARE_BUILD_DEBUG=1>
        $<$<CONFIG:Release>:FIRMWARE_BUILD_RELEASE=1>
    )
endfunction()

function(firmware_add_driver_sources target platform)
    file(GLOB_RECURSE driver_sources CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../drivers/*/common/*.c"
        "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../drivers/*/${platform}/*.c"
    )

    if(driver_sources)
        target_sources(${target} PRIVATE ${driver_sources})
    endif()
endfunction()
