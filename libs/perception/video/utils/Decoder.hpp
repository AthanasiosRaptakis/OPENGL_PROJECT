#ifndef DECODER_HPP
#define DECODER_HPP

#include <turbojpeg.h>

#include <vector>
#include <cstdint>
#include <iostream>
#include <optional>

namespace perception::video::utils
{

    class Decoder
    {
    public:
        Decoder();
        ~Decoder();

        std::optional<std::vector<uint8_t>> decompressJPEG(const std::vector<uint8_t> &jpegData, int width, int height);

    private:
        tjhandle m_handle;
    }

}

#endif
