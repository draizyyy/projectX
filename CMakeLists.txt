cmake_minimum_required(VERSION 3.15)
project(projectX LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(app 
    main/main.cpp 
    gui/tree_visualizer.cpp 
)

target_include_directories(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})