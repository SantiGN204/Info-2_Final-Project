cmake_minimum_required(VERSION 3.16)
project(Info2-ProyectoFinal-2026_2 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

file(GLOB_RECURSE FUENTES CONFIGURE_DEPENDS
    logica/*.cpp logica/*.h
    interfaz/*.cpp interfaz/*.h)

qt_add_executable(Info2-ProyectoFinal-2026_2 main.cpp ${FUENTES})
target_include_directories(Info2-ProyectoFinal-2026_2 PRIVATE logica interfaz)

# Los PNG de la carpeta sprites/ se empaquetan como recursos (":/sprites/nombre.png")
file(GLOB SPRITES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/sprites/*.png)
if(SPRITES)
    qt_add_resources(Info2-ProyectoFinal-2026_2 "sprites"
        PREFIX "/sprites"
        BASE "${CMAKE_CURRENT_SOURCE_DIR}/sprites"
        FILES ${SPRITES})
endif()

target_link_libraries(Info2-ProyectoFinal-2026_2 PRIVATE Qt6::Widgets)
set_target_properties(Info2-ProyectoFinal-2026_2 PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON)
