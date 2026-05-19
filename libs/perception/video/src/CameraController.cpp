#include "CameraController.hpp"

namespace perception::video
{

    CameraController::CameraController(config::CameraConfig const & config)
    {
        m_manager = std::make_unique<CameraManager>(config);
        m_cameraSession = std::make_unique<CameraSession>(m_manager->getCamera());
    }

    void CameraController::registerCameraListener(std::shared_ptr<api::ICameraListener> const &listener)
    {
        m_cameraSession->registerListener(listener);
    }
    void CameraController::start()
    {
        m_cameraSession->start();
    }
    void CameraController::stop()
    {
        m_cameraSession->stop();
    }
}