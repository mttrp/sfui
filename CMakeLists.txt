cmake_minimum_required(VERSION 3.31)
project(sfui)

set(CMAKE_CXX_STANDARD 17)

option(EXAMPLE "asedw3ewrwed" OFF)

add_library(sfui
        ButtonInterface.cpp
        ButtonInterface.hpp
        ContainerInterface.cpp
        ContainerInterface.hpp
        Element.cpp
        Element.hpp
        HContainerElement.cpp
        HContainerElement.hpp
        IconButton.cpp
        IconButton.hpp
        LabelElement.cpp
        LabelElement.hpp
        ScrollBarElement.cpp
        ScrollBarElement.hpp
        TextButton.cpp
        TextButton.hpp
        VContainerElement.cpp
        VContainerElement.hpp)

if(EXAMPLE)
    find_package(SFML 2.5 REQUIRED system window graphics)

    add_executable(sfui_ex
            example/main.cpp
            example/main.hpp
            example/sfui-io.cpp)

    target_link_libraries(sfui_ex
            sfml-system sfml-window sfml-graphics
            sfui)
endif ()