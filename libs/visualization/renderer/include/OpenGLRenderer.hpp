#ifndef OPENGLRENDERER_HPP
#define OPENGLRENDERER_HPP

#include <ICameraListener.hpp>

#include <Config.hpp>
#include <context/RenderingContext.hpp>
#include <shaders/ShaderProgram.hpp>

#include <CameraFrame.hpp>
#include <meshes/QuadMesh.hpp>
#include <ViewPort.hpp>

#include <memory>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <atomic>


using namespace config;
using namespace sensors::video::api;

namespace visualization::renderer
{
    struct ImageTexture
    {
        RawBytes data = {};
        TimeStamp timestamp = 0;
        BufferId id = 0;
        PixelFormat format = PixelFormat::UNDEFINED;
        FrameWidth w = 0;
        FrameHeight h = 0;
    };

    class OpenGLRenderer : public ICameraListener
    {
    public:
        OpenGLRenderer(std::shared_ptr<visualization::context::RenderingContext> const &ctx, ConfigData const &config);

        bool initializeShaders();

        void startRendering();
        void stopRendering();

        void onFrameAvailable(std::shared_ptr<CameraFrame> const &frame) override;

        ~OpenGLRenderer() override;

    private:
        void render();
        void draw();

        void initializeTexture();
        void setViewPort();

        std::shared_ptr<visualization::context::RenderingContext> m_ctx = nullptr;
        ConfigData const m_config;
        std::shared_ptr<shaders::ShaderProgram> m_shaderProgram = nullptr;
        ImageTexture m_CameraTex;
        std::mutex m_frameMutex;
        std::shared_ptr<CameraFrame> m_currentFrame = nullptr;
        GLuint m_textureId;
        GLint m_cameraSamplerLocation;
        meshes::QuadMesh m_quadMesh;
        std::thread m_renderThread;
        std::atomic<bool> m_running = false;
        GLsizei m_backgroundWidth = 0;
        GLsizei m_backgroundHeight = 0;
    };
}

#endif
