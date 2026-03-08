#general information 
cmake_minimum_required(VERSION 3.31)

#cpp options
set(CMAKE_CXX_STANDARD 23)

#Common options
project(PacmanGame VERSION 1.0.0) #solution name
add_executable(${PROJECT_NAME} main.cpp)

set(PACMAN_SOURCES 
    source/render.h
    source/render.cpp
    source/pacmangame.h
    source/pacmangame.cpp
    source/hero.h
    source/hero.cpp
    source/types.h
    source/pch.h
    source/pch.cpp
)

add_library(${PROJECT_NAME}Lib ${PACMAN_SOURCES})
# Link all thirdparty libraries
target_link_libraries(${PROJECT_NAME}Lib glfw glew_s)

#target_include_directories(${PROJECT_NAME}Lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Source)
target_link_libraries(${PROJECT_NAME} ${PROJECT_NAME}Lib)

#folders
set_property(GLOBAL PROPERTY USE_FOLDERS On)   #making all cmake projects in one folder in IDE if OFF (==FALSE)
set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER PacmanGame)
set_target_properties(${PROJECT_NAME}Lib PROPERTIES FOLDER PacmanGame)

include(${CMAKE_SOURCE_DIR}/Automation/CMAKE/CMakeHelpers.cmake)
create_ide_folders(PACMAN_SOURCES)
setup_precompiled_headers(${PROJECT_NAME}Lib source/pch.cpp source/pch.h "${PACMAN_SOURCES}")