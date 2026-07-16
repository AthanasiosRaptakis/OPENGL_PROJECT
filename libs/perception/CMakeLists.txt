cmake_minimum_required(VERSION 3.20)

project(perception)

enable_language(CUDA)

set(TensorRT_LIBRARIES "nvinfer" "nvonnxparser")

add_library(
    perception SHARED Classifier/include/NeuralNet.hpp
                      Classifier/src/NeuralNet.cpp
)

set_target_properties(
    perception
    PROPERTIES LINKER_LANGUAGE CXX
)

target_include_directories(
    perception
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
           ${CMAKE_CURRENT_SOURCE_DIR}/Classifier/include/
    PRIVATE "/usr/include" "/usr/include/x86_64-linux-gnu"
            "/usr/include/x86_64-linux-gnu/tensorrt"
            "/usr/local/cuda-12.8/include"
)

target_link_directories(
    perception PRIVATE "/usr/lib/x86_64-linux-gnu"
    "/usr/lib/x86_64-linux-gnu/tensorrt" "/usr/local/cuda-12.8/lib64"
)

target_link_libraries(
    perception
    PUBLIC sensors
           config
           ${TensorRT_LIBRARIES}
           cudart
           cuda
           nppc
           nppidei
           nppig
)

target_compile_features(perception PUBLIC cxx_std_17)
