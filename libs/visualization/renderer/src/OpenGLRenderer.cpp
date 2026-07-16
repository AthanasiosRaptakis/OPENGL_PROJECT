#include "OpenGLRenderer.hpp"

#include <shaders/source/source.hpp>

#define GL_GLEXT_PROTOTYPES 1 // Activate prototypes for extensions
#include <EGL/egl.h>
#include <EGL/eglext.h>

#include <iostream>
#include <poll.h>
using namespace visualization::context;

namespace visualization::renderer
{
    OpenGLRenderer::OpenGLRenderer(std::shared_ptr<visualization::context::RenderingContext> const &ctx, ConfigData const &config) : m_ctx(ctx),
                                                                                                                                     m_config(config)
    {
        auto format = m_config.cameraConfig.pixelFormat;
        auto cameraConfig = m_config.cameraConfig;

        if (PixelFormat::YUYV == format)
        {
            m_backgroundWidth = cameraConfig.width / 2;
            m_backgroundHeight = cameraConfig.height;
        }
        else if (PixelFormat::RGBA == format)
        {
            m_backgroundWidth = cameraConfig.width;
            m_backgroundHeight = cameraConfig.height;
        }

        m_ctx->generateSurface();
        m_ctx->makeCurrent();
        m_ctx->enableVsync();
        initializeTexture();
        initializeShaders();
        m_quadMesh.initialize();
    }

    void OpenGLRenderer::startRendering()
    {
        m_ctx->releaseContext();

        m_running = true;

        m_renderThread = std::thread(&OpenGLRenderer::render, this);
        std::cout << " Start Rendering!!  " << std::endl;
    }

    void OpenGLRenderer::stopRendering()
    {

        m_running = false;
        if (m_renderThread.joinable())
        {
            m_renderThread.join();
        }
    }

    bool OpenGLRenderer::initializeShaders()
    {
        shaders::Shader vs(shaders::source::vsSource, GL_VERTEX_SHADER);

        if (!vs.compile())
        {
            std::cout << "vertex shader not compiled correctly" << std::endl;
            return false;
        }

        auto format = m_config.cameraConfig.pixelFormat;
        const char *fsSource = nullptr;
        if (PixelFormat::YUYV == format)
        {
            fsSource = shaders::source::fsSourceYUYV;
        }
        else if (PixelFormat::RGBA == format)
        {
            fsSource = shaders::source::fsSource;
        }
        else
        {
            std::cout << "Unknown pixel Format!" << std::endl;
            return false;
        }

        shaders::Shader fs(fsSource, GL_FRAGMENT_SHADER);

        if (!fs.compile())
        {
            std::cout << "fragment shader not compiled correctly" << std::endl;
            return false;
        }

        m_shaderProgram = std::make_shared<shaders::ShaderProgram>();
        m_shaderProgram->attachShader(vs.getId());
        m_shaderProgram->attachShader(fs.getId());

        if (!m_shaderProgram->link())
        {
            std::cout << "ShaderProgram was not linked correctly" << std::endl;
            return false;
        }

        // TODO check programID not NULL

        // Cleanup useless items
        glDetachShader(m_shaderProgram->getId(), vs.getId());
        glDetachShader(m_shaderProgram->getId(), fs.getId());
        glDeleteShader(vs.getId());
        glDeleteShader(fs.getId());

        // find Uniform (m_cameraSamplerLocation)
        m_cameraSamplerLocation = glGetUniformLocation(m_shaderProgram->getId(), "u_CameraTexture");

        glUseProgram(0);
        return true;
    }

    void OpenGLRenderer::initializeTexture()
    {
        glGenTextures(1, &m_textureId);
        glBindTexture(GL_TEXTURE_2D, m_textureId);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_backgroundWidth, m_backgroundHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);

        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void OpenGLRenderer::setViewPort()
    {
        glViewport(0, 0, m_config.windowParams.width, m_config.windowParams.height);
    }

    OpenGLRenderer::~OpenGLRenderer()
    {
        m_running = false;
        if (m_renderThread.joinable())
        {
            m_renderThread.join();
        }

        glDeleteTextures(1, &m_textureId);
    }

    void OpenGLRenderer::render()
    {
        m_ctx->makeCurrent();
        m_ctx->enableVsync();
        while (m_running)
        {
            draw();
        }
        m_ctx->releaseContext();
    }

    void OpenGLRenderer::draw()
    {
        ImageTexture camTex;
        {
            std::lock_guard<std::mutex> lock(m_frameMutex);
            camTex = m_CameraTex;
        }

        if (camTex.data.empty()) //|| camTex.data.size() != 614400)
        {
            m_ctx->swapBuffers();
            std::cout << "Draw - camera Texture not OK " << camTex.data.size() << std::endl;
            return;
        }

        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        setViewPort();

        glUseProgram(m_shaderProgram->getId());
        glUniform1i(m_cameraSamplerLocation, 0);
        glActiveTexture(GL_TEXTURE0);

        glBindTexture(GL_TEXTURE_2D, m_textureId);

        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, m_backgroundWidth, m_backgroundHeight, GL_RGBA, GL_UNSIGNED_BYTE, camTex.data.data());

        m_quadMesh.draw();

        m_ctx->swapBuffers();
    }

    void OpenGLRenderer::onFrameAvailable(std::shared_ptr<CameraFrame> const &frame)
    {
        std::lock_guard<std::mutex> lock(m_frameMutex);
        if (nullptr != frame)
        {
            m_CameraTex.data = frame->getData();
            m_CameraTex.timestamp = frame->getMetadata().timestamp;
            m_CameraTex.id = frame->getMetadata().id;
            m_CameraTex.format = frame->getMetadata().format;
            m_CameraTex.w = frame->getMetadata().w;
            m_CameraTex.h = frame->getMetadata().h;

            std::cout << "OpenGLRenderer::onFrameAvailable: Id: " << m_CameraTex.id << std::endl;
        }
    }
}