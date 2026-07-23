#ifndef TENSORRTENGINE_HPP
#define TENSORRTENGINE_HPP

#include <NvInfer.h>
#include <cuda_runtime.h>

#include <string>
#include <iostream>

namespace perception::video::engine
{

    class TensorRTLogger : public nvinfer1::ILogger
    {
    public:
        void log(Severity severity, char const *msg) noexcept override
        {
            if (severity <= Severity::kWARNING)
            {
                std::cout << "TensorRT:: " << msg << std::endl;
            }
        }
    };

    class TensorRTEngine
    {
    public:
        TensorRTEngine();
        ~TensorRTEngine();

        bool init(std::string const &path);
        void forwardPass(cudaStream_t const &stream);

        void setTensorAddress(std::string const &tensorName, void *address);

    private:
        void initializePlugins();

        nvinfer1::IRuntime *m_runtime = nullptr;
        nvinfer1::ICudaEngine *m_engine = nullptr;
        nvinfer1::IExecutionContext *m_context = nullptr;

        TensorRTLogger m_logger;
    };

}

#endif