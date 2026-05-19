#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <cstdint>
#include <string>

namespace config
{
    enum class SensorType
    {
        LOGITECH_HD_720p,
        KINECT,
        UNDEFINED
    };

    enum class PixelFormat
    {
        RGBA,
        YUYV,
        UNDEFINED
    };

    struct WindowParams
    {
        uint32_t width = 0;
        uint32_t height = 0;
    };

    struct CameraConfig
    {
        SensorType sensorId = SensorType::UNDEFINED;
        PixelFormat pixelFormat = PixelFormat::UNDEFINED;
        uint32_t width = 0;
        uint32_t height = 0;
    };

    struct ConfigData
    {
        WindowParams windowParams = {};
        CameraConfig cameraConfig = {};
    };
}
#endif
