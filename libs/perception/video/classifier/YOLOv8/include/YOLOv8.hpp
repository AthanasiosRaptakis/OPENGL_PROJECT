#ifndef YOLOV8_HPP
#define YOLOV8_HPP

#include <CameraFrame.hpp>

#include <TensorRTEngine.hpp>
#include <VisionData.hpp>

#include <cvcuda/OpCenterCrop.hpp>
#include <cvcuda/OpResize.hpp>
#include <cvcuda/OpConvertTo.hpp>
#include <cvcuda/OpCvtColor.hpp>
#include <cvcuda/OpReformat.hpp>
#include <nvcv/Tensor.hpp>

using namespace sensors::video::api;
using namespace perception::video::api;
using namespace perception::video::engine;

namespace perception::classifier::YOLO
{
    static constexpr int MAX_DETECTIONS = 100;

    struct __align__(16) DetectionOutput
    {
        alignas(16) float boxes[MAX_DETECTIONS * 4];
        alignas(16) int32_t classes[MAX_DETECTIONS];
        alignas(16) float scores[MAX_DETECTIONS];
        int32_t num_detections;
    };

    class YOLOv8
    {
    public:
        YOLOv8(cudaStream_t const &stream);

        ~YOLOv8();

        bool init(std::string const &path);

        std::shared_ptr<VisionData> detectObjects(std::shared_ptr<CameraFrame> const &frame);
        cudaEvent_t cudaFinished();

    private:
        void
        bindBuffers();

        void preprocess(std::shared_ptr<CameraFrame> const &frame);
        void postprocess(std::shared_ptr<VisionData> &result);

        cudaStream_t m_stream = nullptr;
        cudaEvent_t m_cudaFinished;
        std::shared_ptr<TensorRTEngine> m_engine = nullptr;

        cvcuda::CenterCrop m_crop;
        cvcuda::Resize m_resize;
        cvcuda::ConvertTo m_convertTo;
        cvcuda::Reformat m_reformat;
        cvcuda::CvtColor m_cvtColor;

        nvcv::Tensor m_tensorIn;
        nvcv::Tensor m_tensorCropOut;
        nvcv::Tensor m_tensorResizeOut;
        nvcv::Tensor m_tensorRgbU8;
        nvcv::Tensor m_tensorTrtInput;
        nvcv::Tensor m_tensorTrtFinal;

        uint8_t *d_camera_input_raw = nullptr;
        float *d_tensorrt_input = nullptr;

        DetectionOutput *d_output = nullptr;
        DetectionOutput *cpu_output = nullptr;

        VisionData m_visionData;
    };
}
#endif