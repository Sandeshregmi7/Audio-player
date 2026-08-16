#include "AudioDecoder.h"

#include <algorithm>
#include <cctype>
#include <filesystem>

#include "MP3Decoder.h"
#include "WAVDecoder.h"

std::unique_ptr<AudioDecoder> AudioDecoder::create(const std::string& filePath) {
    std::string ext = std::filesystem::path(filePath).extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    if (ext == ".wav") return std::make_unique<WAVDecoder>();
    if (ext == ".mp3") return std::make_unique<MP3Decoder>();
    return nullptr;
}
