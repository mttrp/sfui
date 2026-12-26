cmake_minimum_required(VERSION 3.31)
project(sfui)

set(CMAKE_CXX_STANDARD 17)

option(SFUI_EXAMPLE "build demo executable" OFF)

find_package(SFML 2.5 REQUIRED system window graphics)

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
        sfui/VContainerElement.hpp
        xml-to-sfui/xml-to-sfui.cpp
        xml-to-sfui/xml-to-sfui.hpp
)

target_link_libraries(sfui
        sfml-system sfml-window sfml-graphics)

add_library(xml2sfui
        xml-to-sfui/pugixml/pugixml.cpp
        xml-to-sfui/xml-to-sfui.cpp
        xml-to-sfui/xml-to-sfui.hpp
)

target_link_libraries(xml2sfui
        sfui
)

include_directories(.)

if(SFUI_EXAMPLE)
    add_executable(sfui_ex
            example/main.cpp
            example/main.hpp
            example/sfui-io.cpp)

    target_link_libraries(sfui_ex
            xml2sfui)
endif ()