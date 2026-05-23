#include "Decoder.hpp"

namespace perception::video::utils
{

    Decoder::Decoder()
    {
        m_handle = tjInitDecompress();
    }

    Decoder::~Decoder()
    {
        tjDestroy(m_handle);
    }

    std::optional<std::vector<uint8_t>> Decoder::decompressJPEG(const std::vector<uint8_t> &jpegData, int width, int height)
    {
        if (!tjInstance)
        {
            std::cout << "Error: Failed to initialize TurboJPEG decompressor\n";
            return std::nullopt;
        }

        int subsamp = 0;
        int colorSpace = 0;

        int headerResult = tjDecompressHeader3(
            m_handle, jpegData.data(), jpegData.size(), &width, &height, &subsamp, &colorSpace);

        if (headerResult != 0)
        {
            std::cout << "Error reading JPEG header: " << tjGetErrorStr2(tjInstance) << "\n";
            tjDestroy(m_handle);
            return std::nullopt;
        }

        std::vector<uint8_t> rgbaBuffer(width * height * 4);

        int decompressResult = tjDecompress2(m_handle, jpegData.data(), jpegData.size(), rgbaBuffer.data(),
                                             width, 0, height, TJPF_RGBA, TJFLAG_FASTDCT);

        if (decompressResult != 0)
        {
            std::cout << "Error decompressing JPEG: " << tjGetErrorStr2(m_handle) << "\n";
            tjDestroy(m_handle);
            return std::nullopt;
        }

        return rgbaBuffer;
    }
}