cmake_minimum_required(VERSION 3.16)
project(VisualizadorDICOM LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# DCMTK opcional (para o projeto não travar no seu PC com MinGW)
find_package(DCMTK CONFIG QUIET)

qt_add_executable(VisualizadorDICOM
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(VisualizadorDICOM PRIVATE Qt6::Widgets)

if(DCMTK_FOUND)
    target_link_libraries(VisualizadorDICOM PRIVATE DCMTK::DCMTK)
else()
    message(WARNING "DCMTK não encontrado. O projeto compila, mas para ler DICOM instale DCMTK (ex.: vcpkg + MSVC) conforme README.")
endif()
