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
    using BytesUsed = unsigned long;
    using FrameWidth = uint32_t;
    using FrameHeight = uint32_t;

    using RawBytes = std::vector<uint8_t>;

    struct Metadata
    {
        TimeStamp timestamp = 0;
        BufferId id = 0;
        BytesUsed size = 0;
        FrameWidth w = 0;
        FrameHeight h = 0;
        config::PixelFormat format = config::PixelFormat::UNDEFINED;
    };

    class CameraFrame
    {
    public:
        CameraFrame() = default;

        CameraFrame(RawBytes &&data, Metadata const &info) : m_data(std::move(data)),
                                                             m_metadata(info)
        {
        }

        CameraFrame(CameraFrame &&frame) : m_data(std::move(frame.m_data)),
                                           m_metadata(std::move(frame.m_metadata))
        {
        }

        CameraFrame &operator=(CameraFrame &&other) noexcept
        {
            if (this != &other)
            {
                m_data = std::move(other.m_data);
                m_metadata = std::move(other.m_metadata);
            }

            return *this;
        }

        RawBytes const &getData() const &
        {
            return m_data;
        }

        RawBytes getData() &&
        {
            return std::move(m_data);
        }

        Metadata const &getMetadata() const &
        {
            return m_metadata;
        }

        Metadata getMetadata() &&
        {
            return std::move(m_metadata);
        }

        ~CameraFrame()
        {
        }

    private:
        RawBytes m_data = {};
        Metadata m_metadata = {};
    };
}
#endif
