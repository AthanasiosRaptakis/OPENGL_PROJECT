add_library(glad STATIC ext/glad/src/glad.c)

target_include_directories(glad PUBLIC ext/glad/include)
