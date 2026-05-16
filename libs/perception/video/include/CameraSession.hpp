#ifndef CAMERASESSION_HPP
#define CAMERASESSION_HPP

#include <memory>
#include <vector>
#include <libcamera/framebuffer_allocator.h>
#include <Camera.hpp>
#include <ICameraListener.hpp>

namespace perception::video
{

    class CameraSession
    {
    public:
        CameraSession(std::shared_ptr<video::Camera> const &cam);

        void start();
        void stop();

        void onFrameCaptured(libcamera::Request *request);

        void registerListener(std::shared_ptr<api::ICameraListener> const &listener);

    private:
        void setUpVideoStream();
        void allocateBuffers();
        void initializeCameraRequests();
        void updateListeners(std::shared_ptr<api::CameraFrame> frame);
        const std::vector<std::unique_ptr<libcamera::FrameBuffer>> &getBuffers();

        std::unique_ptr<libcamera::FrameBufferAllocator> m_allocator = nullptr;
        std::shared_ptr<video::Camera> m_camera = nullptr;
        std::unique_ptr<libcamera::Stream> m_stream = nullptr;
        std::vector<std::unique_ptr<libcamera::Request>> m_requests;
        std::vector<std::shared_ptr<api::ICameraListener>> m_listeners;
    };

}

#endif
