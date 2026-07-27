#ifndef SOURCE_HPP
#define SOURCE_HPP

namespace visualization::renderer::shaders::source
{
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

    // Fragment Shader source code
    constexpr const char *fsSource = R"glsl(
        #version 320 es
        precision mediump float;
        
        in vec2 vTexCoord; 
        
        out vec4 FragColor;
        uniform sampler2D u_CameraTexture;
          void main() {
            FragColor = vec4(texture(u_CameraTexture, vec2(vTexCoord.x, vTexCoord.y)).rgb, 1.0);
        }
    )glsl";

    // Fragment Shader source code YUYV
    constexpr const char *fsSourceYUYV = R"glsl(
    #version 320 es
    precision mediump float;
    
    in vec2 vTexCoord; 
    out vec4 FragColor;
    
    uniform sampler2D u_CameraTexture;
    
    void main() {
        vec4 texel = texture(u_CameraTexture, vTexCoord);
        
        float actualWidth = float(textureSize(u_CameraTexture, 0).x) * 2.0;
        float pixelX = vTexCoord.x * actualWidth;
        
        float y;
        if (mod(floor(pixelX), 2.0) < 1.0) {
            y = texel.r; 
        } else {
            y = texel.b; 
        }
        
        float u = texel.g - 0.5; 
        float v = texel.a - 0.5; 
        
        float r = y + 1.403 * v;
        float g = y - 0.344 * u - 0.714 * v;
        float b = y + 1.773 * u;
        
        FragColor = vec4(r, g, b, 1.0);
    }
)glsl";

    // Bounding Box FragShader
    constexpr const char *fsSourcebBox = R"glsl(
    #version 320 es
    precision mediump float;
    
    in vec2 vTexCoord; 
    out vec4 FragColor;
    
    uniform sampler2D u_bBoxTexture;
    
    void main() {
        vec4 texColor = texture(u_bBoxTexture, vTexCoord);
        
        if(texColor.a < 0.1) {
            discard;
        }
        
        FragColor = texColor;
    }
)glsl";

    // Vertex Shader for Bounding Box
    constexpr const char *vsSourcebBox = R"glsl(
        #version 320 es
        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec2 aTexCoord;

        out vec2 vTexCoord;

        uniform vec2 u_Offset; 
        uniform vec2 u_Scale; 

        void main()
        {
            vec2 finalPos = (aPos.xy * u_Scale) + u_Offset;
            
            gl_Position = vec4(finalPos, aPos.z, 1.0);
            vTexCoord = aTexCoord;
        }
    )glsl";
}
#endif