#ifndef SHADERPROGRAM_HPP
#define SHADERPROGRAM_HPP

#include <Shader.hpp>

namespace visualization::renderer::shaders
{
    class ShaderProgram
    {
    public:
        ShaderProgram();
        ~ShaderProgram();

        ShaderProgram(const ShaderProgram &) = delete;
        ShaderProgram &operator=(const ShaderProgram &) = delete;

        void attachShader(GLuint shader);
        bool link();
        GLuint getId();

    private:
        GLuint m_programId;
    };
}
#endif