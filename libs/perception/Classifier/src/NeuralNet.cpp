#include "NeuralNet.hpp"

namespace perception::Classifier
{

    NeuralNet::NeuralNet() {}

    void NeuralNet::process()
    {
        while (m_running)
        {
            processFrame();
        }
    }

    void NeuralNet::startProcessing()
    {
        m_running = true;

        m_classifierThread = std::thread(&NeuralNet::process, this);
        std::cout << " Start Neural Net Processing!!  " << std::endl;
    }

    void NeuralNet::processFrame()
    {
        std::shared_ptr<CameraFrame> frame = nullptr;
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

        /*
        
        */

    }

    void NeuralNet::onFrameAvailable(std::shared_ptr<CameraFrame> const &frame)
    {
        if (nullptr != frame)
        {
            std::lock_guard<std::mutex> lock(m_frameMutex);
            {

                m_frame = frame;
                m_newFrameAvailable = true;

                std::cout << "NeuralNet::onFrameAvailable: Id: " << frame->getMetadata().id << std::endl;
            }
            m_cv.notify_one();
        }
    }

}