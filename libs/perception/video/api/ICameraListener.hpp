#ifndef ICAMERALISTENER_HPP
#define ICAMERALISTENER_HPP

#include "CameraFrame.hpp"

namespace perception::video::api
{

    class ICameraListener
    {
    public:
        virtual void onFrameAvailable(std::shared_ptr<perception::video::api::CameraFrame> frame) = 0;

        virtual ~ICameraListener() = default;
    };

}

#endif
