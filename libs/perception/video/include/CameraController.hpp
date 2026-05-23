#ifndef CAMERACONTROLLER_HPP
#define CAMERACONTROLLER_HPP

#include <CameraManager.hpp>
#include <CameraSession.hpp>

#include <memory>

namespace perception::video
{
    class CameraController
    {
    public:
        CameraController(config::CameraConfig const &config);

        void setCameraCallback(std::function<void(std::shared_ptr<api::CameraFrame> const &)> const &callback);

        void start();
        void stop();

    private:
        std::unique_ptr<CameraManager> m_manager = nullptr;
        std::unique_ptr<CameraSession> m_cameraSession = nullptr;
    };

}

#endif