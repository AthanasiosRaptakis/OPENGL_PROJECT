#include "NeuralNet.hpp"

#include <nvcv/TensorLayout.hpp>
#include <nvcv/DataType.hpp>
#include <nvcv/Size.hpp>
#include <nvcv/TensorShape.hpp>
#include <NvInferPlugin.h>

namespace perception::classifier
{
    NeuralNet::NeuralNet()
        : runtime(nullptr), engine(nullptr), context(nullptr), stream(nullptr),
          d_camera_input_raw(nullptr), d_tensorrt_input(nullptr), d_num_detections(nullptr),
          d_detection_boxes(nullptr), d_detection_scores(nullptr), d_detection_classes(nullptr),
          cpu_num_detections(0)
    {
    }

    NeuralNet::~NeuralNet()
    {
        if (stream)
            cudaStreamDestroy(stream);
        if (d_camera_input_raw)
            cudaFree(d_camera_input_raw);
        if (d_tensorrt_input)
            cudaFree(d_tensorrt_input);
        if (d_num_detections)
            cudaFree(d_num_detections);
        if (d_detection_boxes)
            cudaFree(d_detection_boxes);
        if (d_detection_scores)
            cudaFree(d_detection_scores);
        if (d_detection_classes)
            cudaFree(d_detection_classes);

        if (context)
            delete context;
        if (engine)
            delete engine;
        if (runtime)
            delete runtime;
    }

    void NeuralNet::startProcessing()
    {
        m_running = true;
        m_classifierThread = std::thread(&NeuralNet::process, this);
        std::cout << " Start Neural Net Processing!! " << std::endl;
    }

    void NeuralNet::process()
    {
        while (m_running)
        {
            processFrame();
        }
    }

    void NeuralNet::processFrame()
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

        size_t bytes_to_copy = frame->getMetadata().w * frame->getMetadata().h * 4 * sizeof(uint8_t);
        cudaMemcpyAsync(d_camera_input_raw, frame->getData().data(), bytes_to_copy, cudaMemcpyHostToDevice, stream);

        m_crop(stream, m_tensorIn, m_tensorCropOut, nvcv::Size2D{720, 720});
        m_resize(stream, m_tensorCropOut, m_tensorResizeOut, NVCV_INTERP_LINEAR);

        // 1.  DROP CHANNEL: Μετατροπή από RGBA_U8 (4 κανάλια) σε RGB_U8 (3 κανάλια)
        // Σημείωση: Αν η κάμερά σας παράγει BGRA, αλλάξτε τη σταθερά σε NVCV_COLOR_BGRA2RGB
        m_cvtColor(stream, m_tensorResizeOut, m_tensorRgbU8, NVCV_COLOR_RGBA2RGB);

        // 2.  NORMALIZATION: Μετατροπή των 3 καναλιών U8 σε Float NHWC (3 κανάλια)
        m_convertTo(stream, m_tensorRgbU8, m_tensorTrtInput, 1.0f / 255.0f, 0.0f);

        // 3.  HARDWARE TRANSPOSE: Αλλαγή διάταξης από NHWC Float σε NCHW Float στην GPU
        m_reformat(stream, m_tensorTrtInput, m_tensorTrtFinal);

        // 4. Σύνδεση της μνήμης και εκτέλεση Inference για το TensorRT 11
        context->setTensorAddress("images", d_tensorrt_input);
        context->enqueueV3(stream);

        cudaMemcpyAsync(&cpu_num_detections, d_num_detections, sizeof(int32_t), cudaMemcpyDeviceToHost, stream);
        cudaMemcpyAsync(cpu_boxes.data(), d_detection_boxes, MAX_DETECTIONS * 4 * sizeof(float), cudaMemcpyDeviceToHost, stream);
        cudaMemcpyAsync(cpu_scores.data(), d_detection_scores, MAX_DETECTIONS * sizeof(float), cudaMemcpyDeviceToHost, stream);
        cudaMemcpyAsync(cpu_classes.data(), d_detection_classes, MAX_DETECTIONS * sizeof(int32_t), cudaMemcpyDeviceToHost, stream);

        cudaStreamSynchronize(stream);

        std::vector<Detection> final_results;
        int count = cpu_num_detections;
        float scale_back = 720.0f / 640.0f;

        for (int i = 0; i < count; ++i)
        {
            float score = cpu_scores[i];
            int class_id = static_cast<int>(cpu_classes[i]);
            float x1 = cpu_boxes[i * 4 + 0];
            float y1 = cpu_boxes[i * 4 + 1];
            float x2 = cpu_boxes[i * 4 + 2];
            float y2 = cpu_boxes[i * 4 + 3];

            float final_x1 = (x1 * scale_back) + 280.0f;
            float final_x2 = (x2 * scale_back) + 280.0f;
            float final_y1 = y1 * scale_back;
            float final_y2 = y2 * scale_back;

            final_results.push_back({class_id, score, final_x1, final_y1, final_x2, final_y2});
        }


        
    }

    void NeuralNet::bindBuffers()
    {
        size_t raw_input_size = 1280 * 720 * 4 * sizeof(uint8_t);
        cudaMalloc(&d_camera_input_raw, raw_input_size);
        cudaMalloc(&d_tensorrt_input, 3 * 640 * 640 * sizeof(float));
        cudaMalloc(&d_num_detections, 1 * sizeof(uint32_t));
        cudaMalloc(&d_detection_boxes, MAX_DETECTIONS * 4 * sizeof(float));
        cudaMalloc(&d_detection_scores, MAX_DETECTIONS * sizeof(float));
        cudaMalloc(&d_detection_classes, MAX_DETECTIONS * sizeof(uint32_t));

        context->setTensorAddress("images", d_tensorrt_input);
        context->setTensorAddress("num_detections", d_num_detections);
        context->setTensorAddress("detection_boxes", d_detection_boxes);
        context->setTensorAddress("detection_scores", d_detection_scores);
        context->setTensorAddress("detection_classes", d_detection_classes);

        cpu_boxes.resize(MAX_DETECTIONS * 4);
        cpu_scores.resize(MAX_DETECTIONS);
        cpu_classes.resize(MAX_DETECTIONS);
    }


    bool NeuralNet::init(const std::string &engine_path)
    {
        initLibNvInferPlugins(&m_logger, "");

        std::ifstream file(engine_path, std::ios::binary | std::ios::ate);
        if (!file.good())
        {
            std::cerr << "Failed to open engine file: " << engine_path << std::endl;
            return false;
        }

        size_t size = file.tellg();
        file.seekg(0, std::ios::beg);
        std::vector<char> engine_data(size);
        file.read(engine_data.data(), size);
        file.close();

        runtime = nvinfer1::createInferRuntime(m_logger);
        if (!runtime)
            return false;

        runtime->getPluginRegistry();

        engine = runtime->deserializeCudaEngine(engine_data.data(), size);
        if (!engine)
            return false;

        context = engine->createExecutionContext();
        if (!context)
            return false;

        cudaStreamCreate(&stream);
        bindBuffers();

        nvcv::TensorDataStridedCuda::Buffer img_buf;
        img_buf.strides[3] = sizeof(uint8_t);           // C stride (1 byte)
        img_buf.strides[2] = 4 * img_buf.strides[3];    // W stride (4 bytes)
        img_buf.strides[1] = 1280 * img_buf.strides[2]; // H stride (width * 4)
        img_buf.strides[0] = 720 * img_buf.strides[1];  // N stride

        // Ασφαλές διπλό cast αν το d_camera_input_raw είναι ορισμένο ως int8_t* στο header
        img_buf.basePtr = reinterpret_cast<NVCVByte *>(reinterpret_cast<uint8_t *>(d_camera_input_raw));

        nvcv::TensorShape img_shape({1, 720, 1280, 4}, nvcv::TENSOR_NHWC);
        nvcv::TensorDataStridedCuda img_cuda_data(img_shape, nvcv::TYPE_U8, img_buf);
        m_tensorIn = nvcv::TensorWrapData(img_cuda_data);

        // ** 2. Δημιουργία Ενδιάμεσων Tensors μέσω TensorShape **
        nvcv::TensorShape crop_shape({1, 720, 720, 4}, nvcv::TENSOR_NHWC);
        m_tensorCropOut = nvcv::Tensor(crop_shape, nvcv::TYPE_U8);

        nvcv::TensorShape resize_shape({1, 640, 640, 4}, nvcv::TENSOR_NHWC);
        m_tensorResizeOut = nvcv::Tensor(resize_shape, nvcv::TYPE_U8);

        // ** 3. ΝΕΑ ΠΡΟΣΘΗΚΗ: Δημιουργία 3-κάναλου Tensor U8 για την έξοδο του CvtColor **
        nvcv::TensorShape rgb_u8_shape({1, 640, 640, 3}, nvcv::TENSOR_NHWC);
        m_tensorRgbU8 = nvcv::Tensor(rgb_u8_shape, nvcv::TYPE_U8);

        // ** 4. Δημιουργία των Tensors για το Preprocessing και το TensorRT **
        // 4.1 Ενδιάμεσος Tensor Float με 3 Κανάλια (NHWC) - Αλλαγή από 4 σε 3 κανάλια
        nvcv::TensorShape nhwc_shape({1, 640, 640, 3}, nvcv::TENSOR_NHWC);
        m_tensorTrtInput = nvcv::Tensor(nhwc_shape, nvcv::TYPE_F32);

        // 4.2 Wrapping του d_tensorrt_input ως Καθαρό Planar NCHW με 3 Κανάλια (Παραμένει ως έχει)
        nvcv::TensorDataStridedCuda::Buffer nchw_buf;
        nchw_buf.strides[3] = sizeof(float);             // W stride
        nchw_buf.strides[2] = 640 * nchw_buf.strides[3]; // H stride
        nchw_buf.strides[1] = 640 * nchw_buf.strides[2]; // C stride
        nchw_buf.strides[0] = 3 * nchw_buf.strides[1];   // N stride
        nchw_buf.basePtr = reinterpret_cast<NVCVByte *>(d_tensorrt_input);

        nvcv::TensorShape nchw_shape({1, 3, 640, 640}, nvcv::TENSOR_NCHW);
        nvcv::TensorDataStridedCuda nchw_cuda_data(nchw_shape, nvcv::TYPE_F32, nchw_buf);
        m_tensorTrtFinal = nvcv::TensorWrapData(nchw_cuda_data);

        return true;
    }

    void NeuralNet::onFrameAvailable(std::shared_ptr<CameraFrame> const &frame)
    {
        if (nullptr != frame)
        {
            std::lock_guard<std::mutex> lock(m_frameMutex);
            m_frame = frame;
            m_newFrameAvailable = true;
            std::cout << "NeuralNet::onFrameAvailable: Id: " << frame->getMetadata().id << std::endl;
            m_cv.notify_one();
        }
    }
}