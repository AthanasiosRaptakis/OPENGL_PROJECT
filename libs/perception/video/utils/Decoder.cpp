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

    bool Decoder::decompressJPEG(std::vector<uint8_t> const &jpegData, std::vector<uint8_t> &rgbaBuffer, unsigned long bytesUsed, int width, int height)
    {
        if (!m_handle)
        {
            std::cout << "Error: Failed to initialize TurboJPEG decompressor\n";
            return true;
        }

        int subsamp = 0;
        int colorSpace = 0;

        int headerResult = tjDecompressHeader3(
            m_handle, jpegData.data(), bytesUsed, &width, &height, &subsamp, &colorSpace);

        if (headerResult != 0)
        {
            std::cout << "Error reading JPEG header: " << tjGetErrorStr2(m_handle) << "\n";
            return true;
        }

        int decompressResult = tjDecompress2(m_handle, jpegData.data(), bytesUsed, rgbaBuffer.data(),
                                             width, 0, height, TJPF_RGBA, TJFLAG_FASTDCT);

        if (decompressResult != 0)
        {
            std::cout << "Error decompressing JPEG: " << tjGetErrorStr2(m_handle) << "\n";
            return true;
        }

        return true;
    }
}