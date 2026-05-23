cmake_minimum_required(VERSION 3.20)

project(perception)

find_package(PkgConfig REQUIRED)

pkg_check_modules(LIBCAMERA REQUIRED libcamera)

add_library(
    perception SHARED
    video/api/CameraFrame.hpp
    video/api/ICameraListener.hpp
    video/src/Camera.cpp
    video/src/CameraManager.cpp
    video/src/CameraSession.cpp
    video/src/CameraController.cpp
    video/src/CameraProvider.cpp
    video/include/Camera.hpp
    video/include/CameraManager.hpp
    video/include/CameraSession.hpp
    video/src/CameraProvider.cpp
    video/include/CameraProvider.hpp
    video/utils/Decoder.hpp
    video/utils/Decoder.cpp
)

target_include_directories(
    perception
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
           ${CMAKE_CURRENT_SOURCE_DIR}/video/api
           ${CMAKE_CURRENT_SOURCE_DIR}/video/include
           ${CMAKE_CURRENT_SOURCE_DIR}/video/utils
           ${LIBCAMERA_INCLUDE_DIRS}
           ${LIBCAMERA_INCLUDE_DIRS}/libcamera
)

target_link_libraries(
    perception
    PUBLIC config ${LIBCAMERA_LIBRARIES}
)

target_compile_features(perception PUBLIC cxx_std_17)
