#include "YOLOv8.hpp"

namespace perception::classifier::YOLO
{
    YOLOv8::YOLOv8(cudaStream_t const &stream) : m_stream(stream)
    {
        m_engine = std::make_shared<TensorRTEngine>();
    }

    YOLOv8::~YOLOv8()
    {
        if (cpu_output)
            cudaFreeHost(cpu_output);

        if (d_camera_input_raw)
            cudaFree(d_camera_input_raw);
        if (d_tensorrt_input)
            cudaFree(d_tensorrt_input);

        if (d_output)
            cudaFree(d_output);
    }

    bool YOLOv8::init(std::string const &path)
    {
        m_engine->init(path);
        bindBuffers();

        cudaEventCreateWithFlags(&m_cudaFinished, cudaEventBlockingSync);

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

    void YOLOv8::bindBuffers()
    {
        cudaMallocHost(&cpu_output, sizeof(DetectionOutput));
        size_t raw_input_size = 1280 * 720 * 4 * sizeof(uint8_t);
        cudaMalloc(&d_camera_input_raw, raw_input_size);
        cudaMalloc(&d_tensorrt_input, 3 * 640 * 640 * sizeof(float));

        cudaMalloc(&d_output, sizeof(DetectionOutput));

        m_engine->setTensorAddress("images", d_tensorrt_input);
        m_engine->setTensorAddress("detection_boxes", d_output->boxes);
        m_engine->setTensorAddress("detection_classes", d_output->classes);
        m_engine->setTensorAddress("detection_scores", d_output->scores);
        m_engine->setTensorAddress("num_detections", &d_output->num_detections);
    }

    VisionData YOLOv8::detectObjects(std::shared_ptr<CameraFrame> const &frame)
    {
        preprocess(frame);

        m_engine->forwardPass(m_stream);

        VisionData result;
        result.id = frame->getMetadata().id;
        result.timestamp = frame->getMetadata().timestamp;
        postprocess(result);

        cudaEventRecord(m_cudaFinished, m_stream);

        if (result.m_detectedObjects.has_value())
        {
            std::cout << "[YOLOv8 LOG] Frame ID: " << result.id
                      << " | Timestamp: " << result.timestamp
                      << " | Total Detections: " << result.m_detectedObjects->size() << "\n";

            for (size_t i = 0; i < result.m_detectedObjects->size(); ++i)
            {
                const auto &obj = (*result.m_detectedObjects)[i];
                std::cout << "  -> [" << i << "] Class ID: " << obj.classId
                          << " | BBox: [" << obj.bBox.x1 << ", " << obj.bBox.y1
                          << ", " << obj.bBox.x2 << ", " << obj.bBox.y2 << "]\n";
            }
        }
        else
        {
            std::cout << "[YOLOv8 LOG] Frame ID: " << result.id << " | No detection data available (nullopt).\n";
        }

        return result;
    }
    cudaEvent_t YOLOv8::cudaFinished()
    {
        return m_cudaFinished;
    }

    void YOLOv8::preprocess(std::shared_ptr<CameraFrame> const &frame)
    {
        size_t bytes_to_copy = frame->getMetadata().w * frame->getMetadata().h * 4 * sizeof(uint8_t);
        cudaMemcpyAsync(d_camera_input_raw, frame->getData().data(), bytes_to_copy, cudaMemcpyHostToDevice, m_stream);

        m_crop(m_stream, m_tensorIn, m_tensorCropOut, nvcv::Size2D{720, 720});
        m_resize(m_stream, m_tensorCropOut, m_tensorResizeOut, NVCV_INTERP_LINEAR);

        m_cvtColor(m_stream, m_tensorResizeOut, m_tensorRgbU8, NVCV_COLOR_RGBA2RGB);

        m_convertTo(m_stream, m_tensorRgbU8, m_tensorTrtInput, 1.0f / 255.0f, 0.0f);

        m_reformat(m_stream, m_tensorTrtInput, m_tensorTrtFinal);
    }

    void YOLOv8::postprocess(VisionData &result)
    {
        cudaMemcpyAsync(cpu_output, d_output, sizeof(DetectionOutput), cudaMemcpyDeviceToHost, m_stream);

        //cudaStreamSynchronize(m_stream);

        size_t count = cpu_output->num_detections;

        result.m_detectedObjects.emplace();
        result.m_detectedObjects->reserve(count);

        float scale_back = 720.0f / 640.0f;

        // for (size_t i = 0; i < count; ++i)
        //{
        //     ClassId id = cpu_output->classes[i];
        //     float x1 = (cpu_output->boxes[i * 4] * scale_back) + 280.0f;
        //     float y1 = cpu_output->boxes[i * 4 + 1] * scale_back;
        //     float x2 = (cpu_output->boxes[i * 4 + 2] * scale_back) + 280.0f;
        //     float y2 = cpu_output->boxes[i * 4 + 3] * scale_back;

        //    result.m_detectedObjects->push_back({{x1, y1, x2, y2}, id});
        //}

        for (size_t i = 0; i < count; ++i)
        {
            ClassId id = cpu_output->classes[i];

            float raw_cx = cpu_output->boxes[i * 4 + 0];
            float raw_cy = cpu_output->boxes[i * 4 + 1];
            float raw_w = cpu_output->boxes[i * 4 + 2];
            float raw_h = cpu_output->boxes[i * 4 + 3];

            float cx = (raw_cx * scale_back) + 280.0f;
            float cy = raw_cy * scale_back;
            float w = raw_w * scale_back;
            float h = raw_h * scale_back;

            result.m_detectedObjects->push_back({{cx, cy, w, h}, id});
        }
    }
}