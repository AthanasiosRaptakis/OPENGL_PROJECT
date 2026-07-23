#ifndef VISIONDATA_HPP
#define VISIONDATA_HPP

#include <optional>
#include <vector>

#include <cstdint>

namespace perception::video::api
{

    using TimeStamp = uint64_t;
    using frameId = uint64_t;
    using ClassId = int32_t;

    struct BoundingBox
    {
        float x1 = 0.0; // uper left
        float y1 = 0.0;
        float x2 = 0.0; // down right
        float y2 = 0.0;
    };

    struct detectedObject
    {
        BoundingBox bBox = {};
        ClassId classId = 0;
    };

    struct VisionData
    {
        std::optional<std::vector<detectedObject>> m_detectedObjects;

        frameId id = 0;
        TimeStamp timestamp = 0;
    };

}

#endif
