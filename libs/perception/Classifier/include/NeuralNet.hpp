#ifndef NeuralNet_HPP
#define NeuralNet_HPP

#include <ICameraListener.hpp>

#include <nppi.h>
#include <cuda_runtime.h>

#include <NvInfer.h>

#include <iostream>
#include <memory>
#include <vector>
#include <algorithm>
#include <memory>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <atomic>

using namespace sensors::video::api;

namespace perception::Classifier
{

    class NeuralNet : public ICameraListener
    {
    public:
        NeuralNet();

        void onFrameAvailable(std::shared_ptr<CameraFrame> const &frame) override;

    private:
        void process();
        void startProcessing();
        void processFrame();

        std::shared_ptr<CameraFrame> m_frame = nullptr;
        std::mutex m_frameMutex;
        std::atomic<bool> m_running = false;
        std::atomic<bool> m_newFrameAvailable = false;
        std::thread m_classifierThread;
        std::condition_variable m_cv;

        cudaStream_t stream;
        Npp8u *m_rgbaPtr = nullptr;
        float *m_inputTensor = nullptr;
    };

}

#endif
