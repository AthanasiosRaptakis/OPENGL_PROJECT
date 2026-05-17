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
    OpenGLRenderer::OpenGLRenderer(std::shared_ptr<visualization::context::RenderingContext> const &ctx) : m_ctx(ctx)
    {
        m_ctx->generateSurface();
        m_ctx->makeCurrent();
        m_ctx->enableVsync();
        m_ctx->initializeExtensions();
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

        shaders::Shader fs(shaders::source::fsSourceYUYV, GL_FRAGMENT_SHADER);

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

        glBindTexture(GL_TEXTURE_2D, 0);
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

        if (camTex.data.empty() )//|| camTex.data.size() != 614400)
        {
            m_ctx->swapBuffers();
            std::cout << "Draw - camera Texture not OK " << camTex.data.size() << std::endl;
            return;
        }

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glViewport(0, 0, 1280, 960);

        glUseProgram(m_shaderProgram->getId());
        glUniform1i(m_cameraSamplerLocation, 0);
        glActiveTexture(GL_TEXTURE0);

        glBindTexture(GL_TEXTURE_2D, m_textureId);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 640, 720, 0, GL_RGBA, GL_UNSIGNED_BYTE, camTex.data.data());
        //glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 640, 480, 0, GL_RGBA, GL_UNSIGNED_BYTE, camTex.data.data());

        m_quadMesh.draw();

        glBindTexture(GL_TEXTURE_2D, 0);
        glUseProgram(0);

        m_ctx->swapBuffers();
    }

    void OpenGLRenderer::onFrameAvailable(std::shared_ptr<CameraFrame> frame)
    {
        std::lock_guard<std::mutex> lock(m_frameMutex);
        if (nullptr != frame)
        {
            m_CameraTex.data = frame->getData();
            m_CameraTex.timestamp = frame->getTime();
            m_CameraTex.id = frame->getId();
            std::cout << "onFrameAvailable: Id: " << frame->getId() << std::endl;
        }
    }
}