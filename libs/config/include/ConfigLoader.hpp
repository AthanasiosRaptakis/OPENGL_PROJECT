#ifndef CONFIGLOADER_HPP
#define CONFIGLOADER_HPP

#include <Config.hpp>

#include <cstdint>
#include <string>

namespace config
{
    class ConfigLoader
    {
    public:
        ConfigLoader();
        ConfigData const LoadConfig(std::string const &path) const;
    };
}

#endif
