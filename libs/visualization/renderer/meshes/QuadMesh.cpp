#include <QuadMesh.hpp>

namespace visualization::renderer::meshes
{
    QuadMesh::QuadMesh()
    {
    }

    void QuadMesh::initialize()
    {
        constexpr float quadVertices[] = {
            // Positions (X, Y, Z)   // TexCoords (U, V)
            -1.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // Top-Left
            -1.0f, -1.0f, 0.0f, 1.0f, 1.0f, // Bottom-Left
            1.0f, -1.0f, 0.0f, 0.0f, 1.0f,  // Bottom-Right

            -1.0f, 1.0f, 0.0f, 1.0f, 0.0f, // Top-Left
            1.0f, -1.0f, 0.0f, 0.0f, 1.0f, // Bottom-Right
            1.0f, 1.0f, 0.0f, 0.0f, 0.0f   // Top-Right
        };

        glGenVertexArrays(1, &m_vao);
        glGenBuffers(1, &m_vbo);

        glBindVertexArray(m_vao);

        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

        // Attribute 0: Positions (vec3)
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);

        // Attribute 1: TexCoords (vec2)
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));

        glBindVertexArray(0);
    }

    QuadMesh::~QuadMesh()
    {
        if (m_vbo != 0)
            glDeleteBuffers(1, &m_vbo);
        if (m_vao != 0)
            glDeleteVertexArrays(1, &m_vao);
    }

    void QuadMesh::draw() const
    {
        glBindVertexArray(m_vao);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
    }

}