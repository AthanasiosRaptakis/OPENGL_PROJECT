#include <ConfigLoader.hpp>

#include <iostream>
#include <fstream>

#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace config
{
    ConfigLoader::ConfigLoader()
    {
    }

    ConfigData const ConfigLoader::LoadConfig(std::string const &path) const
    {
        std::ifstream file(path);
        ConfigData config = {};

        if (!file.is_open())
        {
            std::cout << " Config Path Invalid " << std::endl;
        }

        json data;
        try
        {
            data = json::parse(file);
        }
        catch (const std::exception &e)
        {
            return config;
            std::cout << " Parcing Config Failed, error = " << e.what() << std::endl;
        }

        json cameraConfig;
        if (data.contains("camera"))
        {
            cameraConfig = data["camera"];
        }
        else
        {
            std::cout << " No Camera Config found!" << std::endl;
        }

        if (cameraConfig.contains("SensorId"))
        {
            auto sensor = cameraConfig["SensorId"].get<std::string>();

            if (sensor == "Logitech HD 720p")
            {
                config.cameraConfig.sensorId = SensorType::LOGITECH_HD_720p;
            }
            else if (sensor == "Kinect")
            {
                config.cameraConfig.sensorId = SensorType::KINECT;
            }
            else
            {
                config.cameraConfig.sensorId = SensorType::UNDEFINED;
            }
        }
        else
        {
            std::cout << " No SensorId Found!" << std::endl;
        }

        if (cameraConfig.contains("format"))
        {
            auto format = cameraConfig["format"].get<std::string>();
            if (format == "YUYV")
            {
                config.cameraConfig.pixelFormat = PixelFormat::YUYV;
            }
            else if (format == "RGBA")
            {
                config.cameraConfig.pixelFormat = PixelFormat::RGBA;
            }
            else
            {
                config.cameraConfig.pixelFormat = PixelFormat::UNDEFINED;
            }
        }
        else
        {
            std::cout << " No pixel Format found!" << std::endl;
        }

        if (cameraConfig.contains("width"))
        {
            config.cameraConfig.width = cameraConfig["width"].get<uint32_t>();
        }
        else
        {
            std::cout << "CameraConfig has no width " << std::endl;
        }

        if (cameraConfig.contains("height"))
        {
            config.cameraConfig.height = cameraConfig["height"].get<uint32_t>();
        }
        else
        {
            std::cout << "CameraConfig has no height " << std::endl;
        }

        json viewPortConfig;
        if (data.contains("viewport"))
        {
            viewPortConfig = data["viewport"];

            if (viewPortConfig.contains("width"))
            {
                config.windowParams.width = viewPortConfig["width"].get<uint32_t>();
                std::cout << "config.windowParams.width = " << config.windowParams.width << std::endl;
            }
            else
            {
                std::cout << "ViewPort has no width " << std::endl;
            }

            if (viewPortConfig.contains("height"))
            {
                config.windowParams.height = viewPortConfig["height"].get<uint32_t>();
                std::cout << "config.windowParams.height = " << config.windowParams.height << std::endl;
            }
            else
            {
                std::cout << "ViewPort has no height " << std::endl;
            }
        }
        else
        {
            std::cout << " No ViewPort Config found!" << std::endl;
        }
        return config;
    }
}
