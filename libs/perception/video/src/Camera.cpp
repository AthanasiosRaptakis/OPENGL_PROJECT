#include "Camera.hpp"
#include <libcamera/libcamera/formats.h>

namespace perception::video
{

    Camera::Camera(std::shared_ptr<libcamera::Camera> const &cam) : m_nativeCamera(cam)
    {
        m_nativeCamera->acquire();
    }

    void Camera::start()
    {
        m_nativeCamera->start();
    }

    void Camera::stop()
    {
        m_nativeCamera->requestCompleted.disconnect(this);
        m_nativeCamera->stop();
    }

    void Camera::setConfig()
    {
        m_config = m_nativeCamera->generateConfiguration({libcamera::StreamRole::VideoRecording});
        libcamera::StreamConfiguration &streamConfig = (*m_config)[0];
        streamConfig.pixelFormat = libcamera::formats::YUYV;
        streamConfig.size.width = 1280;
        streamConfig.size.height = 720;
        // streamConfig.bufferCount = 1;
        m_config->validate();
        std::cout << "Camera Validated Buffer Count: " << streamConfig.bufferCount << std::endl;
        m_nativeCamera->configure(m_config.get());
        std::cout << "REAL Hardware Pixel Format: " << streamConfig.pixelFormat.toString() << std::endl;
        std::cout << "REAL Hardware Resolution: " << streamConfig.size.toString() << std::endl;
    }

    libcamera::StreamConfiguration &Camera::getStreamConfig()
    {
        return (*m_config)[0];
    }

    std::shared_ptr<libcamera::Camera> Camera::getNativeCamera()
    {
        return m_nativeCamera;
    }

    void Camera::registerOnFrameCapturedCallback(std::function<void(libcamera::Request *request)> const &onFrameCaptured)
    {
        m_nativeCamera->requestCompleted.connect(this, onFrameCaptured);
    }

    std::unique_ptr<libcamera::Request> Camera::createRequest()
    {
        return m_nativeCamera->createRequest();
    }

    void Camera::queueRequest(libcamera::Request *request)
    {
        m_nativeCamera->queueRequest(request);
    }

    Camera::~Camera()
    {
        m_nativeCamera->release();
    }
}
