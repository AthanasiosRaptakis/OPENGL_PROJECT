#include "ShaderProgram.hpp"

namespace visualization::renderer::shaders
{

    ShaderProgram::ShaderProgram()
    {
        m_programId = glCreateProgram();
    }

    ShaderProgram::~ShaderProgram()
    {
        if (m_programId != 0)
        {
            glDeleteProgram(m_programId);
        }
    }

    void ShaderProgram::attachShader(GLuint shader)
    {
        glAttachShader(m_programId, shader);
    }

    bool ShaderProgram::link()
    {
        glLinkProgram(m_programId);

        GLint success = 0;
        glGetProgramiv(m_programId, GL_LINK_STATUS, &success);
        if (success == GL_FALSE)
        {
            return false;
        }
        return true;
    }

    GLuint ShaderProgram::getId()
    {
        return m_programId;
    }

}