#include "Orchestrator.hpp"

namespace perception::video::pipeline
{
    Orchestrator::Orchestrator()
    {
    }

    Orchestrator::~Orchestrator()
    {
        if (m_cudaStream)
        {
            cudaStreamDestroy(m_cudaStream);
        }
    }

    bool Orchestrator::init(std::string const &path)
    {
        bool result = false;
        cudaStreamCreate(&m_cudaStream);

        m_classifier = std::make_shared<YOLOv8>(m_cudaStream);
        result = m_classifier->init(path);
        return result;
    }

    void Orchestrator::startProcessing()
    {
        m_running = true;
        m_classifierThread = std::thread(&Orchestrator::process, this);
        std::cout << " Start Neural Net Processing!! " << std::endl;
    }

    void Orchestrator::process()
    {
        while (m_running)
        {
            processFrame();
        }
    }

    void Orchestrator::processFrame()
    {
        std::shared_ptr<CameraFrame> frame = nullptr;
        {
            std::unique_lock<std::mutex> lock(m_frameMutex);
            m_cv.wait(lock, [this]
                      { return (m_newFrameAvailable || !m_running); });
            if (!m_running)
                return;
            frame = m_frame;
            m_newFrameAvailable = false;
        }

        if (nullptr == frame)
            return;

        //VisionData result = m_classifier->detectObjects(frame);

        //updateListeners(result);
    }

    void Orchestrator::updateListeners(VisionData const &data)
    {
        for (auto &listener : m_listeners)
        {
            listener->onVisionDataAvailable(data);
        }
    }

    void Orchestrator::onFrameAvailable(std::shared_ptr<CameraFrame> const &frame)
    {
        if (nullptr != frame)
        {
            std::lock_guard<std::mutex> lock(m_frameMutex);
            m_frame = frame;
            m_newFrameAvailable = true;
            std::cout << "Orchestrator::onFrameAvailable: Id: " << frame->getMetadata().id << std::endl;
            m_cv.notify_one();
        }
    }

}