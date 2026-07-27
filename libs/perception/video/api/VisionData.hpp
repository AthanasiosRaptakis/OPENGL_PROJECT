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
        float cx = 0.0;
        float cy = 0.0;
        float w = 0.0;
        float h = 0.0;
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
