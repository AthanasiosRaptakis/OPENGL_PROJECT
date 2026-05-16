#ifndef SHADER_HPP
#define SHADER_HPP

#include <GLES3/gl32.h>

namespace visualization::renderer::shaders
{

    class Shader
    {
    public:
        Shader(const char *source, GLenum type);

        bool compile();

        GLuint getId();

    private:
        GLuint m_shader;
    };

}

#endif