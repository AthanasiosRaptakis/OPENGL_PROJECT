#ifndef CAMERAPROVIDER_HPP
#define CAMERAPROVIDER_HPP

#include <ICameraListener.hpp>
#include <CameraController.hpp>
#include <Config.hpp>
#include <Decoder.hpp>

#include <memory>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>

namespace perception::video
{

    class CameraProvider
    {
    public:
        CameraProvider(config::CameraConfig const &config);

        ~CameraProvider();
        void registerCameraListener(std::shared_ptr<api::ICameraListener> const &);

        void start();
        void stop();

    private:
        void decode();
        void startDecoding();
        void decodeFrame();
        void updateListeners(std::shared_ptr<api::CameraFrame> const &frame);
        void onFrameReceived();

        config::CameraConfig const m_config;
        std::unique_ptr<CameraController> m_control = nullptr;
        std::shared_ptr<api::CameraFrame> m_frame = nullptr;
        std::mutex m_frameMutex;
        std::atomic<bool> m_running = false;
        std::atomic<bool>  m_newFrameAvailable = false;
        std::thread m_decoderThread;
        std::condition_variable m_cv;
        std::vector<std::shared_ptr<api::ICameraListener>> m_listeners;
        utils::Decoder m_decoder;
    };

}

#endif
