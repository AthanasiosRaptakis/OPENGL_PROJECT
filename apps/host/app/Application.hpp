#ifndef HEADER_HPP
#define HEADER_HPP

#include <video/include/CameraController.hpp>

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <iostream>
#include <assert.h>
#include <memory>

#include <utils/window.hpp>
#include <context/RenderingContext.hpp>
#include <renderer/include/OpenGLRenderer.hpp>
#include <ViewPort.hpp>

class Application
{
public:
    Application()
    {
        m_display = XOpenDisplay(NULL);
        assert(nullptr != m_display);

        window::WindowSize size = {0, 0, 1280, 960};

        m_context = std::make_shared<visualization::context::RenderingContext>(visualization::ViewPort{size.x0, size.y0, size.width, size.height}, m_display);

        m_window = std::make_shared<window::X11Window>(m_display, m_context->getVisualId(), size);

        m_context->setWindow(m_window->getHandle());

        m_renderer = std::make_shared<visualization::renderer::OpenGLRenderer>(m_context);

        m_cameraController = std::make_shared<perception::video::CameraController>();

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
    std::shared_ptr<window::X11Window> m_window = nullptr;
    std::shared_ptr<visualization::renderer::OpenGLRenderer> m_renderer = nullptr;
    std::shared_ptr<perception::video::CameraController> m_cameraController = nullptr;
};

#endif
