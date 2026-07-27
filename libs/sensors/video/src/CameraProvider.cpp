#include "CameraProvider.hpp"

#include <iostream>

namespace sensors::video
{

    CameraProvider::CameraProvider(config::CameraConfig const &config) : m_config(config)
    {
        m_control = std::make_unique<CameraController>(config);
    }

    void CameraProvider::start()
    {
        m_control->setCameraCallback([this](std::shared_ptr<api::CameraFrame> const &frame) -> void
                                     {
                                         static bool isPinned = false;
                                         if (!isPinned)
                                         {
                                             cpu_set_t cpuset;
                                             CPU_ZERO(&cpuset);
                                             CPU_SET(0, &cpuset);
                                             pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &cpuset);
                                             isPinned = true;
                                         }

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

        cpu_set_t cpuset;
        CPU_ZERO(&cpuset);
        CPU_SET(2, &cpuset); // Pin AI thread to core

        pthread_setaffinity_np(m_decoderThread.native_handle(), sizeof(cpu_set_t), &cpuset);
    }

    void CameraProvider::decodeFrame()
    {
        std::shared_ptr<api::CameraFrame> frame = nullptr;
        {
            std::unique_lock<std::mutex> lock(m_frameMutex);

            m_cv.wait(lock, [this]
                      { return (m_newFrameAvailable || !m_running); });

            frame = m_frame;
            m_newFrameAvailable = false;
        }

        if (nullptr == frame)
        {
            return;
        }

        api::Metadata metadata = frame->getMetadata();
        size_t size = metadata.w * metadata.h * 4;

        std::vector<uint8_t> rgbaData(size);

        if (m_decoder.decompressJPEG(frame->getData(), rgbaData, metadata.size, metadata.w, metadata.h))
        {
            auto result = std::make_shared<api::CameraFrame>(std::move(rgbaData), metadata);

            std::cout << "Decompressed frame with id: " << metadata.id << std::endl;
            updateListeners(result);
        }
        else
        {
            std::cout << "Failed to decompress frame with id: " << metadata.id << std::endl;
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
