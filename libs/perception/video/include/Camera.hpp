#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <Config.hpp>

#include <libcamera/libcamera/camera.h>
#include <libcamera/libcamera/stream.h>
#include <functional>

namespace perception::video
{
    class Camera
    {

    public:
        Camera(std::shared_ptr<libcamera::Camera> const &cam, config::CameraConfig const &config);

        void setConfig();
        std::shared_ptr<libcamera::Camera> getNativeCamera();
        libcamera::StreamConfiguration &getStreamConfig();

        void registerOnFrameCapturedCallback(std::function<void(libcamera::Request *request)> const &onFrameCaptured);
        std::unique_ptr<libcamera::Request> createRequest();
        void queueRequest(libcamera::Request *request);
        config::CameraConfig const &getParams();

        void start();
        void stop();

        ~Camera();

    private:

        std::shared_ptr<libcamera::Camera> m_nativeCamera = nullptr;
        std::unique_ptr<libcamera::CameraConfiguration> m_config = nullptr;
        const config::CameraConfig m_parameters;
    };
}

#endif
