#ifndef CAMERAMANAGER_HPP
#define CAMERAMANAGER_HPP

#include <Camera.hpp>

#include <memory>
#include <libcamera/libcamera/camera_manager.h>
namespace perception::video
{
    class CameraManager
    {
    public:
        CameraManager(config::CameraConfig const & config);

        std::shared_ptr<video::Camera> getCamera();

    private:
        std::unique_ptr<libcamera::CameraManager> m_manager = nullptr;
        std::shared_ptr<video::Camera> m_camera = nullptr;
    };

}

#endif
