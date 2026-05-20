#ifndef HEADER_HPP
#define HEADER_HPP

#include <CameraController.hpp>
#include <ConfigLoader.hpp>
#include <RenderingContext.hpp>
#include <OpenGLRenderer.hpp>
#include <utils/window.hpp>
#include <ViewPort.hpp>

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <iostream>
#include <assert.h>
#include <memory>

class Application
{
public:
    Application()
    {
        m_display = XOpenDisplay(NULL);
        assert(nullptr != m_display);

        m_ConfigLoader = std::make_shared<config::ConfigLoader>();

        const config::ConfigData appConfig = m_ConfigLoader->LoadConfig("/home/thanos/Projects/OpenGLProject/apps/host/app/config/config.json");

        const config::CameraConfig cameraConfig = appConfig.cameraConfig;
        const config::WindowParams windowParams = appConfig.windowParams;

        std::cout << "win.w = " << windowParams.width << std::endl;
        std::cout << "win.h = " << windowParams.height << std::endl;
        std::cout << "cam.w = " << cameraConfig.width << std::endl;
        std::cout << "cam.h = " << cameraConfig.height << std::endl;


        m_viewPort = {0, 0, cameraConfig.width, cameraConfig.height};

        m_context = std::make_shared<visualization::context::RenderingContext>(m_display);

        window::WindowSize size = {0, 0, windowParams.width, windowParams.height};
        m_window = std::make_shared<window::X11Window>(m_display, m_context->getVisualId(), size);

        m_context->setWindow(m_window->getHandle());

        m_renderer = std::make_shared<visualization::renderer::OpenGLRenderer>(m_context, appConfig);

        m_cameraController = std::make_shared<perception::video::CameraController>(cameraConfig);

        m_cameraController->registerCameraListener(m_renderer);
    }

    void startRendering()
    {
        m_renderer->startRendering();
    }

    void stopRendering()
    {
        m_renderer->stopRendering();
    }

    void startVideoCapture()
    {
        m_cameraController->start();
    }

    void stopVideoCapture()
    {
        m_cameraController->stop();
    }

    void displayWindow(std::string const &title)
    {
        XMapWindow(m_display, m_window->getHandle());
        XFlush(m_display);
        XStoreName(m_display, m_window->getHandle(), title.data());
    }

    void destroyWindow()
    {
        XDestroyWindow(m_display, m_window->getHandle());
        XCloseDisplay(m_display);
    }

private:
    Display *m_display = nullptr;
    std::shared_ptr<visualization::context::RenderingContext> m_context = nullptr;
    std::shared_ptr<config::ConfigLoader> m_ConfigLoader = nullptr;
    std::shared_ptr<window::X11Window> m_window = nullptr;
    std::shared_ptr<visualization::renderer::OpenGLRenderer> m_renderer = nullptr;
    std::shared_ptr<perception::video::CameraController> m_cameraController = nullptr;
    visualization::ViewPort m_viewPort = {};
};

#endif
