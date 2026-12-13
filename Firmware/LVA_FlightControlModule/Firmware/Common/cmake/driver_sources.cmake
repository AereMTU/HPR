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

function(firmware_add_lib_sources target)
    set(lib_root "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../lib")
    set(skip_stdio_include FALSE)
    if(ARGC GREATER 1 AND "${ARGV1}" STREQUAL "host")
        set(skip_stdio_include TRUE)
    endif()

    file(GLOB_RECURSE lib_sources CONFIGURE_DEPENDS
        "${lib_root}/*.c"
    )
    file(GLOB_RECURSE lib_entries LIST_DIRECTORIES true CONFIGURE_DEPENDS
        "${lib_root}/*"
    )

    set(lib_include_directories)
    foreach(lib_entry IN LISTS lib_entries)
        if(IS_DIRECTORY "${lib_entry}")
            if(NOT skip_stdio_include OR NOT lib_entry STREQUAL "${lib_root}/stdio")
                list(APPEND lib_include_directories "${lib_entry}")
            endif()
        endif()
    endforeach()

    if(lib_sources)
        target_sources(${target} PRIVATE ${lib_sources})
    endif()

    if(lib_include_directories)
        target_include_directories(${target} PRIVATE ${lib_include_directories})
    endif()
endfunction()
