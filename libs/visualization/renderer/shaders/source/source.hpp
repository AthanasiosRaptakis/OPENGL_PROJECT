#ifndef SOURCE_HPP
#define SOURCE_HPP

namespace visualization::renderer::shaders::source
{

    // Temporary Test Fragment Shader
    /*
    constexpr const char *fsSourceZeroCopy = R"glsl(
        #version 320 es
        precision mediump float;
        out vec4 FragColor;
        void main() {
            FragColor = vec4(1.0, 0.0, 0.0, 1.0); // Pure Red
        }
    )glsl";
    */

    // Fragment Shader Source for Zero Copy

    constexpr const char *fsSourceZeroCopy = R"glsl(
        #version 320 es
        #extension GL_OES_EGL_image_external_essl3 : require
        precision mediump float;
        in vec2 vTexCoord;
        out vec4 FragColor;
        uniform samplerExternalOES u_CameraTexture;
        void main() {
            FragColor = texture(u_CameraTexture, vTexCoord);
        }
    )glsl";

    // Vertex Shader source code
    constexpr const char *vsSource = R"glsl(
        #version 320 es
        layout(location = 0) in vec3 aPos;
        layout(location = 1) in vec2 aTexCoord;
        out vec2 vTexCoord;
        void main() {
            gl_Position = vec4(aPos, 1.0);
            vTexCoord = aTexCoord;
        }
    )glsl";

}

#endif
