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

    constexpr const char *fsSourceYUYV = R"glsl(
        #version 320 es
        precision mediump float;
        
        in vec2 vTexCoord; 
        out vec4 FragColor;
        
        uniform sampler2D u_CameraTexture;
        
        void main() {
            // 1. Διαβάζουμε το Macropixel από το GL_RG texture
            vec4 texel = texture(u_CameraTexture, vTexCoord);
            
            float y = texel.r; // Το κανάλι Red κρατάει τη φωτεινότητα Y
            float u, v;
            
            // 2. Υπολογίζουμε τη στήλη με βάση το πλάτος (1280 / 2 = 640)
            float pixelX = vTexCoord.x * 640.0; 
            
            if (mod(floor(pixelX), 2.0) < 1.0) {
                // Ζυγό pixel: Το κανάλι Green περιέχει το U
                u = texel.g - 0.5;
                // Παίρνουμε το V από το διπλανό pixel δεξιά (offset +1/640)
                v = texture(u_CameraTexture, vec2(vTexCoord.x + (1.0 / 640.0), vTexCoord.y)).g - 0.5;
            } else {
                // Μονό pixel: Το κανάλι Green περιέχει το V
                v = texel.g - 0.5;
                // Παίρνουμε το U από το προηγούμενο pixel αριστερά (offset -1/640)
                u = texture(u_CameraTexture, vec2(vTexCoord.x - (1.0 / 640.0), vTexCoord.y)).g - 0.5;
            }
            
            // 3. Μαθηματική μετατροπή YUV σε RGB (BT.601 standard)
            float r = y + 1.402 * v;
            float g = y - 0.344 * u - 0.714 * v;
            float b = y + 1.772 * u;
            
            // Έξοδος στην οθόνη
            FragColor = vec4(r, g, b, 1.0);
        }
    )glsl";

}

#endif
