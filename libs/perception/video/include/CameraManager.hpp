#ifndef CAMERAMANAGER_HPP
#define CAMERAMANAGER_HPP

#include <memory>
#include <libcamera/libcamera/camera_manager.h>
#include <Camera.hpp>
namespace perception::video
{
    class CameraManager
    {
    public:
        CameraManager();

        std::shared_ptr<video::Camera> getCamera();

    private:
        std::unique_ptr<libcamera::CameraManager> m_manager = nullptr;
        std::shared_ptr<video::Camera> m_camera = nullptr;
    };

}

#endif
