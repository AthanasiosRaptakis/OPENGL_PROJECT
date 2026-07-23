cmake_minimum_required(VERSION 3.20)

project(perception)

enable_language(CUDA)

find_package(CUDAToolkit REQUIRED)

find_package(nvcv_types REQUIRED)
find_package(cvcuda REQUIRED)

find_path(TensorRT_INCLUDE_DIR NvInfer.h PATH_SUFFIXES tensorrt)
find_library(TensorRT_LIBRARY nvinfer)
find_library(TensorRT_ONNX_LIBRARY nvonnxparser)
find_library(TensorRT_PLUGIN_LIBRARY nvinfer_plugin)

add_library(
    perception SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/api/IVisionListener.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/api/VisionData.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/engine/include/TensorRTEngine.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/engine/src/TensorRTEngine.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/classifier/YOLOv8/include/YOLOv8.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/classifier/YOLOv8/src/YOLOv8.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/pipeline/include/Orchestrator.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/pipeline/src/Orchestrator.cpp
)

set_target_properties(
    perception
    PROPERTIES LINKER_LANGUAGE CXX
)

target_include_directories(
    perception
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
           ${CMAKE_CURRENT_SOURCE_DIR}/api
           ${CMAKE_CURRENT_SOURCE_DIR}/engine/include
           ${CMAKE_CURRENT_SOURCE_DIR}/classifier/YOLOv8/include
           ${CMAKE_CURRENT_SOURCE_DIR}/pipeline/include
    PRIVATE ${TensorRT_INCLUDE_DIR}
)

target_link_libraries(
    perception
    PUBLIC sensors
           config
           ${TensorRT_LIBRARY}
           ${TensorRT_ONNX_LIBRARY}
           ${TensorRT_PLUGIN_LIBRARY}
           CUDA::cudart
           CUDA::cuda_driver
    PRIVATE cvcuda nvcv_types
)

target_compile_features(perception PRIVATE cxx_std_20)
