#ifndef IVISIONLISTENER_HPP
#define IVISIONLISTENER_HPP

#include "VisionData.hpp"
#include <memory>

namespace perception::video::api
{

    class IVisionListener
    {
    public:
        virtual void onVisionDataAvailable(std::shared_ptr<VisionData> const &data) = 0;

        virtual ~IVisionListener() = default;
    };

}

#endif