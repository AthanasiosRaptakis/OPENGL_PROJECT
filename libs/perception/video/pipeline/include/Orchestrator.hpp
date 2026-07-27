#ifndef ORCHESTRATOR_HPP
#define ORCHESTRATOR_HPP

#include <ICameraListener.hpp>
#include <IVisionListener.hpp>

#include <YOLOv8.hpp>

#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>
#include <pthread.h>

using namespace sensors::video::api;
using namespace perception::classifier::YOLO;

namespace perception::video::pipeline
{

    class Orchestrator : public ICameraListener
    {
    public:
        Orchestrator();
        ~Orchestrator() override;

        bool init(std::string const &path);
        void registerListener(std::shared_ptr<api::IVisionListener> listener);

        void onFrameAvailable(std::shared_ptr<sensors::video::api::CameraFrame> const &frame) override;

        void updateListeners(std::shared_ptr<VisionData> const &data);

        void startProcessing();

    private:
        void process();
        void processFrame();

        std::shared_ptr<CameraFrame> m_frame = nullptr;
        std::mutex m_frameMutex;
        std::atomic<bool> m_running = false;
        std::atomic<bool> m_newFrameAvailable = false;
        std::thread m_classifierThread;
        std::condition_variable m_cv;

        std::shared_ptr<YOLOv8> m_classifier;
        std::vector<std::shared_ptr<api::IVisionListener>> m_listeners;

        cudaStream_t m_cudaStream = nullptr;
    };
}

#endif