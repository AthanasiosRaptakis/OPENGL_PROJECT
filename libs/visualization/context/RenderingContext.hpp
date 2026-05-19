#ifndef RENDERINGCONTEXT_HPP
#define RENDERINGCONTEXT_HPP

#define EGL_EGLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <EGL/eglext.h>

#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h> //OES extentions

#include <drm/drm_fourcc.h>
#include <X11/Xlib.h>

#include <iostream>

namespace visualization::context
{
    class RenderingContext
    {

    public:
        RenderingContext( Display *display)
            :m_display(display)
        {
            setUp();
        }

        EGLint getVisualId()
        {
            EGLint visualId;
            eglGetConfigAttrib(m_eglDisplay, m_eglConfig, EGL_NATIVE_VISUAL_ID, &visualId);
            return visualId;
        }

        void setWindow(Window const &window)
        {
            m_window = window;
        }

        void generateSurface()
        {
            EGLint surfaceAttributes[] = {
                EGL_RENDER_BUFFER, EGL_BACK_BUFFER,
                EGL_NONE};
            m_eglSurface = eglCreateWindowSurface(m_eglDisplay, m_eglConfig, (EGLNativeWindowType)m_window, surfaceAttributes);
        }

        EGLSurface &getSurface()
        {
            return m_eglSurface;
        }

        void makeCurrent()
        {
            eglMakeCurrent(m_eglDisplay, m_eglSurface, m_eglSurface, m_ctx);
        }

        void releaseContext()
        {
            if (m_eglDisplay != EGL_NO_DISPLAY)
            {
                eglMakeCurrent(m_eglDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
            }
        }

        void swapBuffers()
        {
            eglSwapBuffers(m_eglDisplay, m_eglSurface);
        }

        void enableVsync()
        {
            if (eglSwapInterval(m_eglDisplay, 1) == EGL_FALSE)
            {
                std::cout << "VSync Initialization Failed! error: "
                          << eglGetError() << std::endl;
            }
            else
            {
                std::cout << "SUCCESS: V-Sync is Active!" << std::endl;
            }
        }

        ~RenderingContext()
        {
            eglDestroySurface(m_eglDisplay, m_eglSurface);
            eglDestroyContext(m_eglDisplay, m_ctx);
            eglTerminate(m_eglDisplay);
        }

    private:
        void setUp()
        {
            m_eglDisplay = eglGetPlatformDisplay(EGL_PLATFORM_X11_KHR, m_display, NULL);

            eglInitialize(m_eglDisplay, &m_major, &m_minor);
            // TODO: Test if available version is OK ex. 3.2

            eglBindAPI(EGL_OPENGL_ES_API);

            EGLint configAttributes[] = {
                EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
                EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
                EGL_RED_SIZE, 8,
                EGL_GREEN_SIZE, 8,
                EGL_BLUE_SIZE, 8,
                EGL_ALPHA_SIZE, 8,
                EGL_DEPTH_SIZE, 24,
                EGL_NONE};

            EGLint numConfigs;
            if (!eglChooseConfig(m_eglDisplay, configAttributes, &m_eglConfig, 1, &numConfigs))
            {
                std::cout << "Error eglChooseConfig" << std::endl;
            }

            // Generate Context
            EGLint ctxAttributes[] = {EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 2, EGL_NONE};
            m_ctx = eglCreateContext(m_eglDisplay, m_eglConfig, EGL_NO_CONTEXT, ctxAttributes);
            if (m_ctx == EGL_NO_CONTEXT)
            {
                std::cout << "Context not generated" << std::endl;
            }
        }

    private:
        Display *m_display;
        EGLContext m_ctx;
        EGLSurface m_eglSurface;
        EGLDisplay m_eglDisplay;
        EGLConfig m_eglConfig;
        Window m_window;
        EGLint m_major;
        EGLint m_minor;
        uint64_t m_oldBufferId = 0;
    };
}
#endif
