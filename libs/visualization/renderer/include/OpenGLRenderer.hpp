#ifndef OPENGLRENDERER_HPP
#define OPENGLRENDERER_HPP

#include <ICameraListener.hpp>
#include <IVisionListener.hpp>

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
using namespace perception::video::api;

namespace visualization::renderer
{
    class OpenGLRenderer : public ICameraListener, public IVisionListener
    {
    public:
        OpenGLRenderer(std::shared_ptr<visualization::context::RenderingContext> const &ctx, ConfigData const &config);

        bool initializeShaders();

        void startRendering();
        void stopRendering();

        void onFrameAvailable(std::shared_ptr<CameraFrame> const &frame) override;
        void onVisionDataAvailable(std::shared_ptr<VisionData> const &data) override;

        ~OpenGLRenderer() override;

    private:
        void render();
        void draw();

        void initializeTexture();
        void initializebBoxTexture(const std::string &filepath);

        void setViewPort();

        std::shared_ptr<visualization::context::RenderingContext> m_ctx = nullptr;
        ConfigData const m_config;
        std::shared_ptr<shaders::ShaderProgram> m_shaderProgram = nullptr;
        std::mutex m_frameMutex;
        std::shared_ptr<CameraFrame> m_currentFrame = nullptr;
        GLuint m_textureId;
        GLint m_cameraSamplerLocation;
        meshes::QuadMesh m_quadMesh;
        std::thread m_renderThread;
        std::atomic<bool> m_running = false;
        GLsizei m_backgroundWidth = 0;
        GLsizei m_backgroundHeight = 0;

        // BoundingBox members
        std::mutex m_visDataMutex;
        std::shared_ptr<VisionData> m_visData = nullptr;
        GLuint m_bBoxTextureId;
        std::shared_ptr<shaders::ShaderProgram> m_bBoxShaderProgram = nullptr;
        GLint m_bBoxSamplerLocation;
        GLint m_offsetLocation;
        GLint m_scaleLocation;
    };
}

#endif
