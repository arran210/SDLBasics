if (BUILD_TESTING)
    add_executable(SDLB_Testing
        src/main.cpp
    )

    target_include_directories(SDLB_Testing PRIVATE ../SDLBasics/include)

    if (TARGET SDLB_shared)
        target_link_libraries(SDLB_Testing PRIVATE SDLB_shared)
    elseif (TARGET SDLB_static)
        target_link_libraries(SDLB_Testing PRIVATE SDLB_static)
    else()
        message(FATAL_ERROR "SDLB_Testing requires either SDLB_shared or SDLB_static")
    endif()

    add_test(NAME SDLB_Testing COMMAND SDLB_Testing)
    set_tests_properties(SDLB_Testing PROPERTIES
        ENVIRONMENT "SDL_VIDEODRIVER=dummy"
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    )
endif()