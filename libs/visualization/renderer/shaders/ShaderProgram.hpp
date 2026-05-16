#ifndef SHADERPROGRAM_HPP
#define SHADERPROGRAM_HPP

#include <Shader.hpp>

namespace visualization::renderer::shaders
{
    class ShaderProgram
    {
    public:
        ShaderProgram();

        void attachShader(GLuint shader);
        bool link();
        GLuint getId();

    private:
        GLuint m_programId;
    };
}
#endif