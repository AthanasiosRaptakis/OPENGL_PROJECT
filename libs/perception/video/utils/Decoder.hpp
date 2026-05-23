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

        bool decompressJPEG(std::vector<uint8_t> const &jpegData, std::vector<uint8_t> &rgbaBuffer, unsigned long bytesUsed, int width, int height);

    private:
        tjhandle m_handle;
    };

}

#endif
