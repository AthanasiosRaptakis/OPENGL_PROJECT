#ifndef NEURALNET_HPP
#define NEURALNET_HPP

#include <ICameraListener.hpp>
#include <NvInfer.h>
#include <cuda_runtime.h>
#include <cvcuda/OpCenterCrop.hpp>
#include <cvcuda/OpResize.hpp>
#include <cvcuda/OpConvertTo.hpp>
#include <cvcuda/OpCvtColor.hpp>
#include <cvcuda/OpReformat.hpp>
#include <nvcv/Tensor.hpp>
#include <nvcv/Image.hpp>

#include <fstream>
#include <iostream>
#include <algorithm>
#include <memory>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <atomic>
#include <vector>
using namespace sensors::video::api;

namespace perception::classifier
{
    static constexpr int MAX_DETECTIONS = 100;

    struct Detection
    {
        int class_id;
        float score;
        float x1, y1, x2, y2;
    };

    class TensorRTLogger : public nvinfer1::ILogger
    {
    public:
        void log(Severity severity, const char *msg) noexcept override
        {
            if (severity <= Severity::kWARNING)
            {
                std::cout << "[TensorRT] " << msg << std::endl;
            }
        }
    };

    class NeuralNet : public ICameraListener
    {
    public:
        NeuralNet();
        ~NeuralNet() override;
        bool init(const std::string &engine_path);
        void onFrameAvailable(std::shared_ptr<CameraFrame> const &frame) override;
        void startProcessing();

    private:
        void process();
        void processFrame();
        void bindBuffers();

        std::shared_ptr<CameraFrame> m_frame = nullptr;
        std::mutex m_frameMutex;
        std::atomic<bool> m_running = false;
        std::atomic<bool> m_newFrameAvailable = false;
        std::thread m_classifierThread;
        std::condition_variable m_cv;

        // TensorRT & CUDA
        TensorRTLogger m_logger;
        nvinfer1::IRuntime *runtime;
        nvinfer1::ICudaEngine *engine;
        nvinfer1::IExecutionContext *context;
        cudaStream_t stream;

        // CV-CUDA Operators
        cvcuda::CenterCrop m_crop;
        cvcuda::Resize m_resize;
        cvcuda::ConvertTo m_convertTo;
        cvcuda::Reformat m_reformat;
        cvcuda::CvtColor m_cvtColor;

        // CV-CUDA High-level Image & Tensors
        nvcv::Tensor m_tensorIn;
        nvcv::Tensor m_tensorCropOut;
        nvcv::Tensor m_tensorResizeOut;
        nvcv::Tensor m_tensorRgbU8;
        nvcv::Tensor m_tensorTrtInput;
        nvcv::Tensor m_tensorTrtFinal;

        // GPU Buffers
        uint8_t *d_camera_input_raw;
        float *d_tensorrt_input;
        int32_t *d_num_detections;
        float *d_detection_boxes;
        float *d_detection_scores;
        int32_t *d_detection_classes;

        // CPU Buffers
        int32_t cpu_num_detections = 0;
        std::vector<float> cpu_boxes;
        std::vector<float> cpu_scores;
        std::vector<int32_t> cpu_classes;
    };
}

#endif
