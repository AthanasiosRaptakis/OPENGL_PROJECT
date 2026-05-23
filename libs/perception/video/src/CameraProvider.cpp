#include "CameraProvider.hpp"

namespace perception::video
{

    CameraProvider::CameraProvider(config::CameraConfig const &config) : m_config(config)
    {
        m_control = std::make_unique<CameraController>(config);
    }

    void CameraProvider::start()
    {
        m_control->setCameraCallback([this](std::shared_ptr<api::CameraFrame> const &frame) -> void
                                     {
                                         std::lock_guard<std::mutex> lock(m_frameMutex);
                                         m_frame = frame;

                                         onFrameReceived(); });
        m_control->start();

        if (config::PixelFormat::RGBA == m_config.pixelFormat)
        {
            startDecoding();
        }
    }

    void CameraProvider::stop()
    {
        m_control->stop();
        m_listeners.clear();
    }

    CameraProvider::~CameraProvider()
    {
        stop();

        m_running = false;
        if (m_decoderThread.joinable())
        {
            m_decoderThread.join();
        }
    }

    void CameraProvider::registerCameraListener(std::shared_ptr<api::ICameraListener> const &listener)
    {
        m_listeners.push_back(listener);
    }

    void CameraProvider::updateListeners(std::shared_ptr<api::CameraFrame> const &frame)
    {
        for (auto &listener : m_listeners)
        {
            listener->onFrameAvailable(frame);
        }
    }

    void CameraProvider::decode()
    {
        while (m_running)
        {
            decodeFrame();
        }
    }

    void CameraProvider::startDecoding()
    {
        m_running = true;

        m_decoderThread = std::thread(&CameraProvider::decode, this);
        std::cout << " Start Decoding Camera Frames!!  " << std::endl;
    }

    void CameraProvider::decodeFrame()
    {
        {
            std::unique_lock<std::mutex> lock(m_frameMutex);

            m_cv.wait(lock, [this]
                      { return (m_newFrameAvailable || !m_running); });

            m_decoder.decompressJPEG(m_frame);

            updateListeners(m_frame);

            m_newFrameAvailable = false;
        }
    }

    void CameraProvider::onFrameReceived()
    {

        if (config::PixelFormat::UNDEFINED == m_config.pixelFormat)
        {
            std::cout << "Received camera frame with undefined pixel format!" << std::endl;
            return;
        }

        if (config::PixelFormat::YUYV == m_config.pixelFormat)
        {
            updateListeners(m_frame);
            return;
        }
        else
        {
            m_newFrameAvailable = true;
            m_cv.notify_one();
        }
    }

}
