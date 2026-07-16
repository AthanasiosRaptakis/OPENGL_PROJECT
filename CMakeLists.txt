cmake_minimum_required(VERSION 3.20)
project(OGLProject LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Output folders
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# X11
find_package(X11 REQUIRED)

# OpenGL and EGL
find_package(OpenGL REQUIRED COMPONENTS EGL)

# Internal libraries
add_subdirectory(ext)

add_subdirectory(libs/visualization)
add_subdirectory(libs/sensors)
add_subdirectory(libs/config)
add_subdirectory(libs/perception)
# Applications
add_subdirectory(apps/host)
