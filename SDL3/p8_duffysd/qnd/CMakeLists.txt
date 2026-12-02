cmake_minimum_required(VERSION 3.22)
project(QND)

find_package(SDL3 CONFIG)
find_package(SDL3_image CONFIG)

set(QND_SOURCES src/qnd/frameRate.cpp src/qnd/spriteSheet.cpp src/qnd/initializer.cpp
#        include/qnd/initializer.hpp
#        include/qnd/list.hpp
        src/qnd/math.cpp
#        include/qnd/math.hpp
#        include/qnd/audioInfo.hpp
        src/qnd/sound.cpp
#        include/qnd/sound.hpp
        src/qnd/stateMachine/Framework.cpp
#        include/qnd/stateMachine/Framework.hpp
        src/qnd/stateMachine/State.cpp
#        include/qnd/stateMachine/State.hpp
)

if(QND_ASSET_DIR)
    add_executable(compile_resource src/compile_resource.cpp)
#CMAKE_BINARY_DIR
    set_property(TARGET compile_resource PROPERTY RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/compile_resource")
    get_target_property(COMPILE_RESOURCE_OUTPUT_DIR compile_resource RUNTIME_OUTPUT_DIRECTORY)
    set(ASSET_OUTPUT_HEADER "${COMPILE_RESOURCE_OUTPUT_DIR}/include/assets.h")
    set(ASSET_OUTPUT_SOURCE "${COMPILE_RESOURCE_OUTPUT_DIR}/src/assets.c")
    file(GLOB ASSET_STUFF "${QND_ASSET_DIR}/*")

    add_custom_command(
            OUTPUT ${ASSET_OUTPUT_HEADER} ${ASSET_OUTPUT_SOURCE}
            COMMAND $<TARGET_FILE:compile_resource> ${ASSET_STUFF}
            DEPENDS compile_resource ${ASSET_STUFF}
            WORKING_DIRECTORY ${COMPILE_RESOURCE_OUTPUT_DIR}
    )

    add_library(ASSETS ${ASSET_OUTPUT_SOURCE})
    target_include_directories(ASSETS PUBLIC "${COMPILE_RESOURCE_OUTPUT_DIR}/include")
    target_link_libraries(ASSETS PUBLIC SDL3::SDL3)

endif ()

add_library(QND ${QND_SOURCES})
target_link_libraries(QND PRIVATE SDL3::SDL3 SDL3_image::SDL3_image)
target_include_directories(QND PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)