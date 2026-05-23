cmake_minimum_required(VERSION 3.20)

project(perception)

find_package(PkgConfig REQUIRED)

pkg_check_modules(LIBCAMERA REQUIRED libcamera)

find_library(TURBOJPEG_LIBRARIES NAMES turbojpeg)
find_path(TURBOJPEG_INCLUDE_DIRS NAMES turbojpeg.h)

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
           ${TURBOJPEG_INCLUDE_DIRS}
)

target_link_libraries(
    perception
    PUBLIC config ${LIBCAMERA_LIBRARIES} ${TURBOJPEG_LIBRARIES}
)

target_compile_features(perception PUBLIC cxx_std_17)
