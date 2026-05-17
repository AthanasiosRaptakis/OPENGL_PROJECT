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
                        m_id(0)//,
                        //m_releaseCallback(nullptr)
        {
        }
        //, std::function<void()> callback
        CameraFrame(RawBytes &&data, TimeStamp t, BufferId id) : m_data(std::move(data)),
                                                                 m_timestamp(t),
                                                                 m_id(id) //,
                                                                          // m_releaseCallback(callback)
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
            //std::cout << "Release Camera Frame Id: " << m_id << std::endl;
            // m_data.clear();
            // release();
        }

    private:
        RawBytes m_data = {};
        TimeStamp m_timestamp;
        BufferId m_id;
        // std::function<void()> m_releaseCallback;
        /*
                void release()
                {
                    if (m_releaseCallback)
                    {
                        m_releaseCallback();
                        m_releaseCallback = nullptr;
                    }
                }
        */
    };
}
#endif
