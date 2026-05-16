#include <Shader.hpp>

#include <iostream>

namespace visualization::renderer::shaders
{
    Shader::Shader(const char *source, GLenum type)
    {
        m_shader = glCreateShader(type);
        glShaderSource(m_shader, 1, &source, nullptr);
    }

    bool Shader::compile()
    {
        glCompileShader(m_shader);

        // Check for errors
        GLint success = 0;
        glGetShaderiv(m_shader, GL_COMPILE_STATUS, &success);

        if (success == GL_FALSE)
        {
            std::cout << "Shader not compiled!" << std::endl;
            glDeleteShader(m_shader);
            return false;
        }
        return true;
    }

    GLuint Shader::getId()
    {
        return m_shader;
    }

}