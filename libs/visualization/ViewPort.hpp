#ifndef VIEWPORT_HPP
#define VIEWPORT_HPP
namespace visualization
{
    struct ViewPort
    {
        ViewPort() : x0(0),
                     y0(0),
                     width(0),
                     height(0)
        {
        }

        ViewPort(int x, int y, unsigned int w, unsigned int h) : x0(x),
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
}
#endif
