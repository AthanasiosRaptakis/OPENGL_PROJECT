#include "CameraSession.hpp"
#include <iostream>
#include <sys/mman.h>
#include <cstring>

namespace perception::video
{

    CameraSession::CameraSession(std::shared_ptr<video::Camera> const &cam) : m_camera(cam)
    {
        setUpVideoStream();
        allocateBuffers();
        initializeCameraRequests();
    }

    void CameraSession::registerListener(std::shared_ptr<api::ICameraListener> const &listener)
    {
        m_listeners.push_back(listener);
    }

    void CameraSession::updateListeners(std::shared_ptr<api::CameraFrame> frame)
    {
        for (auto &listener : m_listeners)
        {
            listener->onFrameAvailable(frame);
        }
    }

    void CameraSession::setUpVideoStream()
    {
        m_camera->setConfig();
    }

    void CameraSession::allocateBuffers()
    {
        // Allocator Buffers
        m_allocator = std::make_unique<libcamera::FrameBufferAllocator>(m_camera->getNativeCamera());
        auto streamConfig = m_camera->getStreamConfig();
        m_stream = std::unique_ptr<libcamera::Stream>(streamConfig.stream());
        m_allocator->allocate(m_stream.get());
    }

    const std::vector<std::unique_ptr<libcamera::FrameBuffer>> &CameraSession::getBuffers()
    {
        return m_allocator->buffers(m_stream.get());
    }

    void CameraSession::start()
    {
        m_camera->registerOnFrameCapturedCallback(std::bind(&CameraSession::onFrameCaptured, this, std::placeholders::_1));
        m_camera->start();

        for (auto &request : m_requests)
        {
            m_camera->queueRequest(request.get());
        }
    }

    void CameraSession::stop()
    {
        m_camera->stop();
    }

    void CameraSession::initializeCameraRequests()
    {
        uint64_t id = 0;
        auto const &buffers = getBuffers();
        for (auto &buffer : buffers)
        {
            std::unique_ptr<libcamera::Request> request = m_camera->createRequest();

            // Connect buffer with request
            request->addBuffer(m_stream.get(), buffer.get());

            buffer->setCookie(id++);

            // Save request to keep item alive
            m_requests.push_back(std::move(request));
        }
    }

    void CameraSession::onFrameCaptured(libcamera::Request *request)
    {
        if (nullptr == request || libcamera::Request::RequestCancelled == request->status())
        {
            std::cout << " Frame Error Request Error!!" << std::endl;

            return;
        }

        libcamera::FrameBuffer *buffer = request->findBuffer(m_stream.get());
        auto &metadata = buffer->metadata();
        if (libcamera::FrameMetadata::FrameError != metadata.status)
        {

            api::TimeStamp timestamp = buffer->metadata().timestamp;
            api::BufferId id = buffer->cookie();
            api::FileDescriptor fd = buffer->planes()[0].fd.get();
            size_t size = buffer->planes()[0].length;

            void *kernelAddress = mmap(NULL, size, PROT_READ, MAP_SHARED, fd, 0);
            if (kernelAddress == MAP_FAILED)
            {
                std::cout << " Failed to get RGB image from camera!" << std::endl;
                return;
            }

            // std::function<void()> releaseCallback = [this, request]()
            // {
            //    request->reuse(libcamera::Request::ReuseBuffers);
            //    this->m_camera->queueRequest(request);
            //};

            std::vector<uint8_t> rgbBytes(size);

            std::cout<<" Camera captured size: " <<size<<", id: "<<id<< std::endl;
            std::memcpy(rgbBytes.data(), kernelAddress, size);

            munmap(kernelAddress, size);

            auto cameraframe = std::make_shared<api::CameraFrame>(std::move(rgbBytes), timestamp, id);//, releaseCallback);

            updateListeners(cameraframe);
            request->reuse(libcamera::Request::ReuseBuffers);
            m_camera->queueRequest(request);
        }
        else
        {
            std::cout << " Frame Error !!" << std::endl;
            // reuse request
            request->reuse(libcamera::Request::ReuseBuffers);
            m_camera->queueRequest(request);
        }
    }

}