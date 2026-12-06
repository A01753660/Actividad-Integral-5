cmake_minimum_required(VERSION 3.16)
project(actividad_mapas CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(actividad_mapas main.cpp)


configure_file(bitacora_ordenada.csv ${CMAKE_CURRENT_BINARY_DIR}/bitacora_ordenada.csv COPYONLY)
