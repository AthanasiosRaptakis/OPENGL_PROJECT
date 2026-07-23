add_executable(demo_app main.cpp)

target_sources(
    demo_app
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp app/Application.hpp
            ${CMAKE_CURRENT_SOURCE_DIR}/utils/window.hpp
)

target_include_directories(
    demo_app
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/
)
target_link_libraries(
    demo_app
    PRIVATE visualization
            sensors
            perception
            config
            X11::X11
            OpenGL::EGL
            OpenGL::GL
            cvcuda
)
