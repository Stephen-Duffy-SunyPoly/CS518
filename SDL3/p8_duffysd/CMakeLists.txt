cmake_minimum_required(VERSION 3.22)
project(p8_duffysd)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

find_package(SDL3 CONFIG QUIET)
find_package(SDL3_image CONFIG REQUIRED)

if(NOT SDL3_FOUND)
    message("SDL3 not found installed on local system, downloading...")
    fetchcontent_declare(
            SDL3
            GIT_REPOSITORY https://github.com/libsdl-org/SDL
            GIT_TAG release-3.4.14
    )

    fetchcontent_makeavailable(SDL3)
endif ()

# asset compiler
set(QND_ASSET_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets")

# load the qnd library
add_subdirectory(qnd)

#regular application stuff
add_executable(p8_duffysd main.cpp
        MenuState.cpp
        MenuState.hpp
        globalThings.cpp
        globalThings.hpp
        AboutState.cpp
        AboutState.hpp
        StartStoryState.cpp
        StartStoryState.hpp
        GameState.cpp
        GameState.hpp
        PauseState.cpp
        PauseState.hpp
        LooseState.cpp
        LooseState.hpp
        WinState.cpp
        WinState.hpp)

if (MSVC)
    # /W4 is the second-highest warning level for MSVC
    target_compile_options(p8_duffysd PRIVATE /W4)
else()
    # all other non Microsoft compilers
    target_compile_options(p8_duffysd PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_link_libraries(p8_duffysd PRIVATE SDL3::SDL3 SDL3_image::SDL3_image QND ASSETS)
