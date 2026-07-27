#include "OpenGLRenderer.hpp"

#include <shaders/source/source.hpp>

#define GL_GLEXT_PROTOTYPES 1 // Activate prototypes for extensions
#include <EGL/egl.h>
#include <EGL/eglext.h>

#define STB_IMAGE_IMPLEMENTATION
#include "utils/stb_image.h"

#include <iostream>
#include <vector>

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

        // enable alpha blending
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        m_ctx->enableVsync();
        initializeTexture();
        initializebBoxTexture("/home/thanos/Projects/OpenGLProject/assets/BoundingBox_256x256.png");
        initializeShaders();
        m_quadMesh.initialize();
    }

    void OpenGLRenderer::startRendering()
    {
        m_ctx->releaseContext();

        m_running = true;

        m_renderThread = std::thread(&OpenGLRenderer::render, this);
        std::cout << " Start Rendering!!  " << std::endl;

        cpu_set_t cpuset;
        CPU_ZERO(&cpuset);
        CPU_SET(6, &cpuset); // Pin AI thread to core

        pthread_setaffinity_np(m_renderThread.native_handle(), sizeof(cpu_set_t), &cpuset);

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

        // find Uniform for camera texture
        m_cameraSamplerLocation = glGetUniformLocation(m_shaderProgram->getId(), "u_CameraTexture");

        // setUp bounding bBox shader program
        shaders::Shader vsbBox(shaders::source::vsSourcebBox, GL_VERTEX_SHADER);
        if (!vsbBox.compile())
        {
            std::cout << "vertex shader not compiled correctly" << std::endl;
            return false;
        }
        shaders::Shader fsbBox(shaders::source::fsSourcebBox, GL_FRAGMENT_SHADER);

        if (!fsbBox.compile())
        {
            std::cout << " Bounding Box fragment shader not compiled correctly" << std::endl;
            return false;
        }

        m_bBoxShaderProgram = std::make_shared<shaders::ShaderProgram>();
        m_bBoxShaderProgram->attachShader(vsbBox.getId());
        m_bBoxShaderProgram->attachShader(fsbBox.getId());
        m_bBoxShaderProgram->link();

        // find Uniform for PNG texture
        m_bBoxSamplerLocation = glGetUniformLocation(m_bBoxShaderProgram->getId(), "u_bBoxTexture");
        m_offsetLocation = glGetUniformLocation(m_bBoxShaderProgram->getId(), "u_Offset");
        m_scaleLocation = glGetUniformLocation(m_bBoxShaderProgram->getId(), "u_Scale");

        // cleanUp
        glDetachShader(m_shaderProgram->getId(), vs.getId());
        glDetachShader(m_shaderProgram->getId(), fs.getId());
        glDeleteShader(fs.getId());
        glDeleteShader(vs.getId());

        glDetachShader(m_bBoxShaderProgram->getId(), vsbBox.getId());
        glDetachShader(m_bBoxShaderProgram->getId(), fsbBox.getId());
        glDeleteShader(fsbBox.getId());
        glDeleteShader(vsbBox.getId());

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

    void OpenGLRenderer::initializebBoxTexture(const std::string &filepath)
    {
        int width, height, nrChannels;

        stbi_set_flip_vertically_on_load(true);

        unsigned char *data = stbi_load(filepath.c_str(), &width, &height, &nrChannels, 4);

        if (!data)
        {
            std::cout << "Failed to load PNG: " << filepath << std::endl;
        }

        glGenTextures(1, &m_bBoxTextureId);
        glBindTexture(GL_TEXTURE_2D, m_bBoxTextureId);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

        stbi_image_free(data);
        glBindTexture(GL_TEXTURE_2D, 0);

        std::cout << "Custom Box PNG loaded successfully! Dimensions: " << width << "x" << height << std::endl;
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
        glDeleteTextures(1, &m_bBoxTextureId);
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
        {
            std::lock_guard<std::mutex> lock(m_frameMutex);
            frame = m_currentFrame;
        }

        std::shared_ptr<VisionData> visData = nullptr;
        {
            std::lock_guard<std::mutex> lock(m_visDataMutex);
            visData = m_visData;
        }

        if (nullptr == frame) //|| camTex.data.size() != 614400)
        {
            m_ctx->swapBuffers();
            std::cout << "Draw - camera Texture not OK " << std::endl;
            return;
        }

        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        setViewPort();

        glUseProgram(m_shaderProgram->getId());
        glUniform1i(m_cameraSamplerLocation, 0);
        glActiveTexture(GL_TEXTURE0);

        glBindTexture(GL_TEXTURE_2D, m_textureId);

        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, m_backgroundWidth, m_backgroundHeight, GL_RGBA, GL_UNSIGNED_BYTE, frame->getData().data());

        m_quadMesh.draw();

        if (visData != nullptr && visData->m_detectedObjects.has_value())
        {
            glUseProgram(m_bBoxShaderProgram->getId());

            glActiveTexture(GL_TEXTURE1);
            glBindTexture(GL_TEXTURE_2D, m_bBoxTextureId);
            glUniform1i(m_bBoxSamplerLocation, 1);

            float screenW = static_cast<float>(m_config.windowParams.width);
            float screenH = static_cast<float>(m_config.windowParams.height);

            for (const auto &obj : visData->m_detectedObjects.value())
            {
                //if (0 == obj.classId)
                {
                    float cx = obj.bBox.cx;
                    float cy = obj.bBox.cy;
                    float w = obj.bBox.w;
                    float h = obj.bBox.h;

                    // Transform to Normalized Device Coordinates
                    float ndcCx = 1.0f - (cx / screenW) * 2.0f;
                    float ndcCy = 1.0f - (cy / screenH) * 2.0f;

                    float ndcW = w / screenW;
                    float ndcH = h / screenH;

                    glUniform2f(m_offsetLocation, ndcCx, ndcCy);
                    glUniform2f(m_scaleLocation, ndcW, ndcH);

                    m_quadMesh.draw();

                    //break;
                }
            }
        }

        m_ctx->swapBuffers();
    }

    void OpenGLRenderer::onFrameAvailable(std::shared_ptr<CameraFrame> const &frame)
    {
        std::lock_guard<std::mutex> lock(m_frameMutex);
        if (nullptr != frame)
        {

            m_currentFrame = frame;
            std::cout << "OpenGLRenderer::onFrameAvailable: Id: " << m_currentFrame->getMetadata().id << std::endl;
        }
    }

    void OpenGLRenderer::onVisionDataAvailable(std::shared_ptr<VisionData> const &data)
    {
        std::lock_guard<std::mutex> lock(m_visDataMutex);
        if (nullptr != data)
        {
            m_visData = data;
            std::cout << "OpenGLRenderer::onVisionDataAvailable: Id: " << m_visData->id << std::endl;
        }
    }

}