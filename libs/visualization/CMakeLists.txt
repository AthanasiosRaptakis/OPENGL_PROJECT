cmake_minimum_required(VERSION 3.20)

project(visualization)

add_library(
    visualization SHARED
    renderer/src/OpenGLRenderer.cpp
    scene/src/SceneVisualizer.cpp
    context/RenderingContext.hpp
    ViewPort.hpp
    renderer/meshes/QuadMesh.cpp
    renderer/shaders/Shader.cpp
    renderer/shaders/ShaderProgram.cpp
    utils/stb_image.h
)

target_include_directories(
    visualization
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
           ${CMAKE_CURRENT_SOURCE_DIR}/context
           ${CMAKE_CURRENT_SOURCE_DIR}/renderer/include
           ${CMAKE_CURRENT_SOURCE_DIR}/renderer/shaders
           ${CMAKE_CURRENT_SOURCE_DIR}/renderer/meshes
           ${CMAKE_CURRENT_SOURCE_DIR}/renderer
           ${CMAKE_CURRENT_SOURCE_DIR}/scene/include
           ${CMAKE_CURRENT_SOURCE_DIR}/utils
)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GLESv3 REQUIRED glesv2)

target_link_libraries(
    visualization
    PRIVATE sensors
            perception
            config
            ${X11_LIBRARIES}
            ${EGL_LIB}
            ${GLES_LIB}
            ${GLESv3_LIBRARIES}
)

target_compile_features(visualization PUBLIC cxx_std_17)
