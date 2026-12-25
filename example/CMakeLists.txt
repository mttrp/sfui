cmake_minimum_required(VERSION 3.31)
project(sfui_ex)

find_package(SFML 2.5 REQUIRED system window graphics)

add_executable(sfui_ex main.cpp
        sfui-io.cpp
        main.hpp)

target_link_libraries(sfui_ex
        sfml-system sfml-window sfml-graphics
        sfui)
