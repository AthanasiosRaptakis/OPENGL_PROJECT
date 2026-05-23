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

    private:
    tjhandle m_handle;

}




    std::optional<std::vector<uint8_t>> decompress(const std::vector<uint8_t> &jpegData, int width, int height)
    {
        tjhandle tjInstance = tjInitDecompress();
        if (!tjInstance)
        {
            std::cout << "Error: Failed to initialize TurboJPEG decompressor\n";
            return std::nullopt;
        }

        int subsamp = 0;
        int colorSpace = 0;

        int headerResult = tjDecompressHeader3(
            tjInstance, jpegData.data(), jpegData.size(), &width, &height, &subsamp, &colorSpace);

        if (headerResult != 0)
        {
            std::cout << "Error reading JPEG header: " << tjGetErrorStr2(tjInstance) << "\n";
            tjDestroy(tjInstance);
            return std::nullopt;
        }

        std::vector<uint8_t> rgbaBuffer(width * height * 4);

        int decompressResult = tjDecompress2(tjInstance, jpegData.data(), jpegData.size(), rgbaBuffer.data(),
                                             width, 0, height, TJPF_RGBA, TJFLAG_FASTDCT);

        // tjDecompress2(handle, jpegBuf, jpegSize, dstBuf, width, pitch, height, TJPF_RGB, TJFLAG_FASTDCT);

        if (decompressResult != 0)
        {
            std::cout << "Error decompressing JPEG: " << tjGetErrorStr2(tjInstance) << "\n";
            tjDestroy(tjInstance);
            return std::nullopt;
        }

        tjDestroy(tjInstance);
        return rgbaBuffer;
    }
}

#endif
