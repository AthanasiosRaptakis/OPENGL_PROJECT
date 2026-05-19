cmake_minimum_required(VERSION 3.20)

project(config)

add_library(config SHARED src/ConfigLoader.cpp)

target_include_directories(
    config
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(
    config
    PRIVATE ext_json
)

target_compile_features(config PUBLIC cxx_std_17)
