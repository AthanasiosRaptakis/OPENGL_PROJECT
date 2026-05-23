#ifndef ICAMERALISTENER_HPP
#define ICAMERALISTENER_HPP

#include "CameraFrame.hpp"
#include <memory>

namespace perception::video::api
{

    class ICameraListener
    {
    public:
        virtual void onFrameAvailable(std::shared_ptr<CameraFrame> const &frame) = 0;

        virtual ~ICameraListener() = default;
    };

}

#endif
