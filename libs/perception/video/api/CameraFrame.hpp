#ifndef CAMERAFRAME_HPP
#define CAMERAFRAME_HPP

#include <Config.hpp>

#include <functional>
#include <iostream>
#include <cstdint>

namespace perception::video::api
{
    using TimeStamp = uint64_t;
    using BufferId = uint64_t;
    using FileDescriptor = int;

    using FrameWidth = uint32_t;
    using FrameHeight = uint32_t;

    using RawBytes = std::vector<uint8_t>;

    struct Metadata
    {
        TimeStamp timestamp = 0;
        BufferId id = 0;
        FrameWidth w = 0;
        FrameHeight h = 0;
        config::PixelFormat format = config::PixelFormat::UNDEFINED;
    };

    class CameraFrame
    {
    public:
        CameraFrame(RawBytes &&data, Metadata const &info) : m_data(std::move(data)),
                                                             m_metadata(info)
        {
        }

        Metadata const &getMetadata()
        {
            return m_metadata;
        }

        RawBytes const &getData()
        {
            return m_data;
        }

        ~CameraFrame()
        {
        }

    private:
        const RawBytes m_data = {};
        const Metadata m_metadata = {};
    };
}
#endif
