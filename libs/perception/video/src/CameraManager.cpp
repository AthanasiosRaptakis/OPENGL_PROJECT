#include "CameraManager.hpp"

namespace perception::video
{

    CameraManager::CameraManager(config::CameraConfig const & config)
    {
        m_manager = std::make_unique<libcamera::CameraManager>();
        m_manager->start();

        std::string cameraId = m_manager->cameras()[0]->id();
        m_camera = std::make_shared<video::Camera>(m_manager->get(cameraId),config);

    }

    std::shared_ptr<Camera> CameraManager::getCamera()
    {
        return m_camera;
    }
    
}
