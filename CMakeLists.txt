cmake_minimum_required(VERSION 3.31)
project(sfui)

set(CMAKE_CXX_STANDARD 17)

add_library(sfui STATIC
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
