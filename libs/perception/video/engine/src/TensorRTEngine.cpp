#include "TensorRTEngine.hpp"
#include <NvInferPlugin.h>

#include <vector>
#include <memory>
#include <fstream>

namespace perception::video::engine
{

    TensorRTEngine::TensorRTEngine() : m_runtime(nullptr),
                                       m_engine(nullptr),
                                       m_context(nullptr)
    {
        m_logger = TensorRTLogger();
    }

    TensorRTEngine::~TensorRTEngine()
    {
        if (m_context)
        {
            delete m_context;
        }

        if (m_engine)
        {
            delete m_engine;
        }

        if (m_runtime)
        {
            delete m_runtime;
        }
    }

    void TensorRTEngine::initializePlugins()
    {
        initLibNvInferPlugins(&m_logger, "");
    }

    bool TensorRTEngine::init(std::string const &path)
    {
        initializePlugins();

        std::ifstream file(path, std::ios::binary | std::ios::ate);
        if (!file.good())
        {
            std::cerr << "Failed to open engine file: " << path << std::endl;
            return false;
        }

        size_t size = file.tellg();
        file.seekg(0, std::ios::beg);
        std::vector<char> engineData(size);
        file.read(engineData.data(), size);
        file.close();

        m_runtime = nvinfer1::createInferRuntime(m_logger);
        if (!m_runtime)
            return false;

        m_runtime->getPluginRegistry();

        m_engine = m_runtime->deserializeCudaEngine(engineData.data(), size);
        if (!m_engine)
            return false;

        m_context = m_engine->createExecutionContext();
        if (!m_context)
            return false;

        return true;
    }

    void TensorRTEngine::forwardPass(cudaStream_t const &stream)
    {
        m_context->enqueueV3(stream);
    }

    void TensorRTEngine::setTensorAddress(std::string const &tensorName, void *address)
    {
        m_context->setTensorAddress(tensorName.c_str(), address);
    }

}