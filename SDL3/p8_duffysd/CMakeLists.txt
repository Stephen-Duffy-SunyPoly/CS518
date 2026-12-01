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
add_executable(compile_resource compile_resource.cpp)
set_property(TARGET compile_resource PROPERTY RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/temp")
set(ASSET_OUTPUT_HEADER "${CMAKE_CURRENT_BINARY_DIR}/assets.h")
set(ASSET_OUTPUT_SOURCE "${CMAKE_CURRENT_BINARY_DIR}/assets.c")
file(GLOB ASSET_STUFF "${CMAKE_CURRENT_SOURCE_DIR}/assets/*")

add_custom_command(
        OUTPUT ${ASSET_OUTPUT_HEADER} ${ASSET_OUTPUT_SOURCE}
        COMMAND $<TARGET_FILE:compile_resource> ${ASSET_STUFF}
        DEPENDS compile_resource ${ASSET_STUFF}
        WORKING_DIRECTORY ${CMAKE_CURRENT_BIN_DIR}
)

add_subdirectory(qnd)

#set(QND_SOURCES qnd/frameRate.cpp qnd/spriteSheet.cpp qnd/initializer.cpp
#        qnd/initializer.hpp
#        qnd/list.hpp
#        qnd/math.cpp
#        qnd/math.hpp
#        qnd/audioInfo.hpp
#        qnd/sound.cpp
#        qnd/sound.hpp
#        qnd/stateMachine/Framework.cpp
#        qnd/stateMachine/Framework.hpp
#        qnd/stateMachine/State.cpp
#        qnd/stateMachine/State.hpp)

#regular application stuff
add_executable(p8_duffysd main.cpp  ${ASSET_OUTPUT_SOURCE}
        MenuState.cpp
        MenuState.hpp
        globalThings.cpp
        globalThings.hpp)

if (MSVC)
    # /W4 is the second-highest warning level for MSVC
    target_compile_options(p8_duffysd PRIVATE /W4)
else()
    # all other non Microsoft compilers
    target_compile_options(p8_duffysd PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_include_directories(p8_duffysd PRIVATE ${CMAKE_CURRENT_BINARY_DIR})

target_link_libraries(p8_duffysd PRIVATE SDL3::SDL3 SDL3_image::SDL3_image QND)
