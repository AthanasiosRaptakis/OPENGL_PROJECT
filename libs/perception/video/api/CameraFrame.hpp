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

    class CameraFrame
    {
    public:
        CameraFrame(TimeStamp t, BufferId id, FileDescriptor fd, std::function<void()> callback) : m_timestamp(t),
                                                                                                   m_id(id),
                                                                                                   m_fd(fd),
                                                                                                   m_releaseCallback(callback)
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
        FileDescriptor getFd()
        {
            return m_fd;
        }

        ~CameraFrame()
        {
            std::cout << "Release Camera Frame Id: " << m_id << std::endl;
            release();
        }

    private:
        const TimeStamp m_timestamp;
        const BufferId m_id;
        const FileDescriptor m_fd;
        std::function<void()> m_releaseCallback;

        void release()
        {
            if (m_releaseCallback)
            {
                m_releaseCallback();
                m_releaseCallback = nullptr;
            }
        }
    };
}
#endif
