#general information 
cmake_minimum_required(VERSION 3.31)

#cpp options
set(CMAKE_CXX_STANDARD 23)

#Common options
project(SnakeGame VERSION 1.0.0) #solution name
add_executable(${PROJECT_NAME} main.cpp)

set(SNAKE_SOURCES 
    source/render.h
    source/render.cpp
    source/snakegame.h
    source/snakegame.cpp
    source/snake.h
    source/snake.cpp
    source/types.h
    source/pch.h
    source/pch.cpp
)

# Add GLFW library
add_subdirectory(../../thirdparty/glfw-3.4 "${CMAKE_CURRENT_BINARY_DIR}/glfw_build")
include_directories(../../thirdparty/glfw-3.4/include)
set_property(TARGET glfw PROPERTY FOLDER thirdparty/GLFW3)
set_property(TARGET uninstall PROPERTY FOLDER thirdparty/GLFW3)
set_property(TARGET update_mappings PROPERTY FOLDER thirdparty/GLFW3)

# Add Glew library
set(BUILD_UTILS OFF CACHE BOOL "utilities" FORCE)
add_subdirectory(../../thirdparty/glew/build/cmake "${CMAKE_CURRENT_BINARY_DIR}/glew_build")
include_directories(../../thirdparty/glew/include)
set_property(TARGET glew_s PROPERTY FOLDER thirdparty/GLEW)
set_property(TARGET glew   PROPERTY FOLDER thirdparty/GLEW)

add_library(${PROJECT_NAME}Lib ${SNAKE_SOURCES})
# Link all thirdparty libraries
target_link_libraries(${PROJECT_NAME}Lib glfw glew_s)

#target_include_directories(${PROJECT_NAME}Lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Source)
target_link_libraries(${PROJECT_NAME} ${PROJECT_NAME}Lib)

#folders
set_property(GLOBAL PROPERTY USE_FOLDERS On)   #making all cmake projects in one folder in IDE if OFF (==FALSE)
set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER SnakeGame)
set_target_properties(${PROJECT_NAME}Lib PROPERTIES FOLDER SnakeGame)

include(${CMAKE_SOURCE_DIR}/Automation/CMAKE/CMakeHelpers.cmake)
create_ide_folders(SNAKE_SOURCES)
setup_precompiled_headers(${PROJECT_NAME}Lib source/pch.cpp source/pch.h "${SNAKE_SOURCES}")