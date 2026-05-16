#ifndef QUADMESH_HPP
#define QUADMESH_HPP

#include <GLES3/gl32.h>

namespace visualization::renderer::meshes
{

    class QuadMesh
    {
    public:
        QuadMesh();
        ~QuadMesh();

        void initialize();
        
        // Prevent accidental copying of hardware resource handles
        QuadMesh(const QuadMesh &) = delete;
        QuadMesh &operator=(const QuadMesh &) = delete;

        void draw() const;

    private:
        GLuint m_vao = 0;
        GLuint m_vbo = 0;
    };

}

#endif
