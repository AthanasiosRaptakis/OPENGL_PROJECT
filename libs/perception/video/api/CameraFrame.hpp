#ifndef CAMERAFRAME_HPP
#define CAMERAFRAME_HPP

#include <functional>
#include <iostream>
#include <cstdint>

namespace perception::video::api
{
    using TimeStamp = uint64_t;
    using BufferId = uint64_t;
    using FileDescriptor = int;
    using RawBytes = std::vector<uint8_t>;

    class CameraFrame
    {
    public:
        CameraFrame() : m_data({}),
                        m_timestamp(0),
                        m_id(0)
        {
        }
        //, std::function<void()> callback
        CameraFrame(RawBytes &&data, TimeStamp t, BufferId id) : m_data(std::move(data)),
                                                                 m_timestamp(t),
                                                                 m_id(id)
        {
        }

        TimeStamp getTime()
        {
            return m_timestamp;
        }

        BufferId getId()
        {
            return m_id;
        }

        RawBytes getData()
        {
            return m_data;
        }

        ~CameraFrame()
        {
            m_data.clear();
        }

    private:
        RawBytes m_data = {};
        TimeStamp m_timestamp;
        BufferId m_id;
    };
}
#endif
