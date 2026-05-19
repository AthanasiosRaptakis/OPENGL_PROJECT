#ifndef CAMERACONTROLLER_HPP
#define CAMERACONTROLLER_HPP

#include <memory>

#include <CameraManager.hpp>
#include <CameraSession.hpp>
#include <ICameraListener.hpp>
#include <Camera.hpp>
#include <Config.hpp>

namespace perception::video
{
    class CameraController
    {
    public:
        CameraController(config::CameraConfig const & config);
        void registerCameraListener(std::shared_ptr<api::ICameraListener>const&);

        void start();
        void stop();
        
    private:
        std::unique_ptr<CameraManager> m_manager = nullptr;
        std::unique_ptr<CameraSession> m_cameraSession = nullptr;
    };

}

#endif