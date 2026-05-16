#include "CameraController.hpp"

namespace perception::video
{

    CameraController::CameraController()
    {
        m_manager = std::make_unique<CameraManager>();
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