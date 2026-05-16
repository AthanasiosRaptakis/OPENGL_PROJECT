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

        shaders::Shader fs(shaders::source::fsSourceZeroCopy, GL_FRAGMENT_SHADER);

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
        // glBindTexture(GL_TEXTURE_EXTERNAL_OES, m_textureId);

        glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        // glBindTexture(GL_TEXTURE_EXTERNAL_OES, 0);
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
        std::shared_ptr<CameraFrame> frame = nullptr;
        EGLImageKHR eglImage;
        {
            std::lock_guard<std::mutex> lock(m_frameMutex);
            frame = m_frame;
        }
        if (nullptr == frame)
        {
            return;
        }

        eglImage = m_ctx->getEglImage(frame->getId(), frame->getFd(), 1280, 960, 2560);

        if (EGL_NO_IMAGE_KHR == eglImage)
        {
            return;
        }

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glViewport(0, 0, 1280, 960);

        glUseProgram(m_shaderProgram->getId());
        glUniform1i(m_cameraSamplerLocation, 0);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_EXTERNAL_OES, m_textureId);
        glEGLImageTargetTexture2DOES(GL_TEXTURE_EXTERNAL_OES, eglImage);

        m_quadMesh.draw();

        // glBindTexture(GL_TEXTURE_EXTERNAL_OES, 0);
        // glUseProgram(0);
        //glFlush();

        std::cout << "SwapBuffers: Id: " << frame->getId() << std::endl;

        m_ctx->swapBuffers();

        //glFinish();

        m_ctx->freeEglImage(eglImage);
    }

    void OpenGLRenderer::onFrameAvailable(std::shared_ptr<CameraFrame> frame)
    {
        if (nullptr != frame || (!m_running))
        {
            std::lock_guard<std::mutex> lock(m_frameMutex);
            m_frame.reset();
            m_frame = frame;
            std::cout << "onFrameAvailable: Id: " << frame->getId() << std::endl;
        }
    }
}