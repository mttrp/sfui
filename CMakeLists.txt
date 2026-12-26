cmake_minimum_required(VERSION 3.31)
project(sfui)

set(CMAKE_CXX_STANDARD 17)

option(EXAMPLE "asedw3ewrwed" OFF)

add_library(sfui
        sfui/ButtonInterface.cpp
        sfui/ButtonInterface.hpp
        sfui/ContainerInterface.cpp
        sfui/ContainerInterface.hpp
        sfui/Element.cpp
        sfui/Element.hpp
        sfui/HContainerElement.cpp
        sfui/HContainerElement.hpp
        sfui/IconButton.cpp
        sfui/IconButton.hpp
        sfui/LabelElement.cpp
        sfui/LabelElement.hpp
        sfui/ScrollBarElement.cpp
        sfui/ScrollBarElement.hpp
        sfui/TextButton.cpp
        sfui/TextButton.hpp
        sfui/VContainerElement.cpp
        sfui/VContainerElement.hpp)

if(EXAMPLE)
    find_package(SFML 2.5 REQUIRED system window graphics)

    add_executable(sfui_ex
            example/main.cpp
            example/main.hpp
            example/sfui-io.cpp)

    target_include_directories(sfui_ex PUBLIC .)

    target_link_libraries(sfui_ex
            sfml-system sfml-window sfml-graphics
            sfui)
endif ()