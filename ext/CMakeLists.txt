cmake_minimum_required(VERSION 3.14)
project(external_libs)

include(FetchContent)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(JSON_BuildTests
    OFF
    CACHE INTERNAL ""
)

fetchcontent_declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
fetchcontent_makeavailable(json)

add_library(ext_json INTERFACE)

target_link_libraries(
    ext_json
    INTERFACE nlohmann_json::nlohmann_json
)

target_include_directories(
    ext_json
    INTERFACE $<BUILD_INTERFACE:${json_SOURCE_DIR}/>
)
