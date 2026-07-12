cmake_minimum_required(VERSION 3.20)

project(perception)

find_package(CUDA REQUIRED)

include_directories(${TensorRT_INCLUDE_DIRS} ${CUDA_INCLUDE_DIRS})

add_library(perception SHARED)

target_include_directories(
    perception
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(
    perception
    PUBLIC config nvinfer cudart
)

target_compile_features(perception PUBLIC cxx_std_17)
