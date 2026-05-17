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
#include <unordered_map>

#include <ViewPort.hpp>

namespace visualization::context
{
    inline PFNEGLCREATEIMAGEKHRPROC eglCreateImageKHR = nullptr;
    inline PFNEGLDESTROYIMAGEKHRPROC eglDestroyImageKHR = nullptr;
    inline PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glEGLImageTargetTexture2DOES = nullptr;

    class RenderingContext
    {

    public:
        RenderingContext(ViewPort const &viewPort, Display *display)
            : m_viewPort(viewPort),
              m_display(display)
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
                std::cout << "WARNING: eglSwapInterval failed! Error code: "
                          << eglGetError() << std::endl;
            }
            else
            {
                std::cout << "SUCCESS: V-Sync interval set to 1" << std::endl;
            }
        }

        EGLImageKHR getEglImage(uint64_t bufferId, int fd, uint32_t width, uint32_t height, uint32_t stride)
        {

            EGLint attribs[] = {
                EGL_WIDTH, static_cast<EGLint>(width),
                EGL_HEIGHT, static_cast<EGLint>(height),
                EGL_LINUX_DRM_FOURCC_EXT, DRM_FORMAT_YUYV,
                EGL_DMA_BUF_PLANE0_FD_EXT, fd,
                EGL_DMA_BUF_PLANE0_OFFSET_EXT, 0,
                EGL_DMA_BUF_PLANE0_PITCH_EXT, static_cast<EGLint>(stride),
                // EGL_IMPORT_SYNC_TYPE_EXT, EGL_IMPORT_IMPLICIT_SYNC_EXT,
                EGL_NONE};

            std::cout << "Creating EGLImage for Buffer ID: " << bufferId << std::endl;

            return eglCreateImageKHR(m_eglDisplay, EGL_NO_CONTEXT, EGL_LINUX_DMA_BUF_EXT, NULL, attribs);
        }

        void freeEglImage(EGLImageKHR image)
        {
            if (m_eglDisplay != EGL_NO_DISPLAY && image != EGL_NO_IMAGE_KHR)
            {
                eglDestroyImageKHR(m_eglDisplay, image);
            }
        }

        void initializeExtensions()
        {
            eglCreateImageKHR = (PFNEGLCREATEIMAGEKHRPROC)eglGetProcAddress("eglCreateImageKHR");
            eglDestroyImageKHR = (PFNEGLDESTROYIMAGEKHRPROC)eglGetProcAddress("eglDestroyImageKHR");
            glEGLImageTargetTexture2DOES = (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");

            if (!eglCreateImageKHR || !eglDestroyImageKHR || !glEGLImageTargetTexture2DOES)
            {
                std::cout << "Initialize extentions failed!" << std::endl;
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

            // Bind embeded version API
            eglBindAPI(EGL_OPENGL_ES_API);

            /*EGLint configAttributes[] = {
                  EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
                  EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
                  EGL_RED_SIZE, 8,
                  EGL_GREEN_SIZE, 8,
                  EGL_BLUE_SIZE, 8,
                  EGL_DEPTH_SIZE, 24,
                  EGL_NONE};*/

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
        ViewPort m_viewPort;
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
