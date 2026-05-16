#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <EGL/egl.h>

namespace window
{

    struct WindowSize
    {
        WindowSize(int x, int y, unsigned int w, unsigned int h) : x0(x),
                                                                   y0(y),
                                                                   width(w),
                                                                   height(h)
        {
        }

        int x0 = 0;
        int y0 = 0;
        unsigned int width = 0;
        unsigned int height = 0;
    };

    class X11Window
    {
    public:
        X11Window(Display *display, EGLint visualId, WindowSize const &size)
            : m_size(size)
        {

            // find info for Visual at X11
            XVisualInfo visualTemplate;
            visualTemplate.visualid = visualId;
            int numVisuals;
            XVisualInfo *visualInfo = XGetVisualInfo(display, VisualIDMask, &visualTemplate, &numVisuals);

            Colormap colormap = XCreateColormap(display, RootWindow(display, visualInfo->screen), visualInfo->visual, AllocNone);

            XSetWindowAttributes windowAttribs;
            windowAttribs.colormap = colormap;
            windowAttribs.event_mask = ExposureMask | KeyPressMask | StructureNotifyMask; // What Events you need

            m_handle = XCreateWindow(
                display, RootWindow(display, visualInfo->screen),
                m_size.x0, m_size.y0, m_size.width, m_size.height, 0, // position and size
                visualInfo->depth, InputOutput,
                visualInfo->visual,
                CWColormap | CWEventMask, &windowAttribs);

            // Free visualInfo
            XFree(visualInfo);
        }

        Window getHandle()
        {
            return m_handle;
        }

    private:
        WindowSize m_size;
        Window m_handle;
    };
}

#endif