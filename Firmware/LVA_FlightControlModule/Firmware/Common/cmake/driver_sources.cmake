function(firmware_add_driver_sources target platform)
    file(GLOB_RECURSE driver_sources CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../drivers/*/common/*.c"
        "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../drivers/*/${platform}/*.c"
    )

    if(driver_sources)
        target_sources(${target} PRIVATE ${driver_sources})
    endif()
endfunction()
