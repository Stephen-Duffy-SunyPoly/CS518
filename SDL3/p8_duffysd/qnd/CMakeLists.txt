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

add_library(QND ${QND_SOURCES})
target_link_libraries(QND PRIVATE SDL3::SDL3 SDL3_image::SDL3_image)
target_include_directories(QND PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)