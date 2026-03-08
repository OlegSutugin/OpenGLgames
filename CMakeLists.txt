cmake_minimum_required(VERSION 3.31.0)

#common options
set(PROJECT_NAME OpenGLGames)
project(${PROJECT_NAME} VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin) #executable file in that directory
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin) #libraries to that directory too

set_property(GLOBAL PROPERTY USE_FOLDERS ON)   #making all cmake projects in one folder in IDE if OFF (==FALSE)
set(CMAKE_SUPPRESS_REGENERATION  TRUE)  #deleting ZERO_CHECK project in IDE

# Add GLFW library
add_subdirectory(thirdparty/glfw-3.4 "${CMAKE_CURRENT_BINARY_DIR}/glfw_build")
include_directories(thirdparty/glfw-3.4/include)
set_property(TARGET glfw PROPERTY FOLDER thirdparty/GLFW3)
set_property(TARGET uninstall PROPERTY FOLDER thirdparty/GLFW3)
set_property(TARGET update_mappings PROPERTY FOLDER thirdparty/GLFW3)

# Add Glew library
set(BUILD_UTILS OFF CACHE BOOL "utilities" FORCE)
add_subdirectory(thirdparty/glew/build/cmake "${CMAKE_CURRENT_BINARY_DIR}/glew_build")
include_directories(thirdparty/glew/include)
set_property(TARGET glew_s PROPERTY FOLDER thirdparty/GLEW)
set_property(TARGET glew   PROPERTY FOLDER thirdparty/GLEW)

#structure
add_subdirectory(projects/SnakeGame) #inner cmakelists
add_subdirectory(projects/PacmanGame) #inner cmakelists
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT PacmanGame)

system_info()