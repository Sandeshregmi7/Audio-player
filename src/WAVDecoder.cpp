#include "WAVDecoder.h"

#include <cstring>
#include <filesystem>
#include <fstream>

namespace {

struct RiffChunk {
    char id[4];
    unsigned char size[4];
};

long long chunkSize(const RiffChunk& c) {
    return static_cast<long long>(c.size[0]) |
           (static_cast<long long>(c.size[1]) << 8) |
           (static_cast<long long>(c.size[2]) << 16) |
           (static_cast<long long>(c.size[3]) << 24);
}

}  // namespace

bool WAVDecoder::load(const std::string& filePath) {
    durationSeconds = 0.0f;
    sampleRate = 0;
    channels = 0;
    lastError.clear();

    if (!std::filesystem::exists(filePath)) {
        lastError = "File does not exist.";
        return false;
    }
    if (std::filesystem::path(filePath).extension() != ".wav") {
        lastError = "This is not a WAV file.";
        return false;
    }

    std::ifstream in(filePath, std::ios::binary);
    if (!in) {
        lastError = "Could not open file.";
        return false;
    }

    char riff[4];
    char wave[4];
    unsigned char overallSize[4];

    if (!in.read(riff, 4) || std::memcmp(riff, "RIFF", 4) != 0) {
        lastError = "Not a RIFF file.";
        return false;
    }
    if (!in.read(reinterpret_cast<char*>(overallSize), 4)) {
        lastError = "Truncated header.";
        return false;
    }
    if (!in.read(wave, 4) || std::memcmp(wave, "WAVE", 4) != 0) {
        lastError = "Not a WAVE file.";
        return false;
    }

    int audioFormat = 0;
    int numChannels = 0;
    long sampleRateLong = 0;
    long byteRate = 0;
    bool gotFmt = false;
    long long dataSize = -1;

    while (in.good()) {
        RiffChunk chunk;
        if (!in.read(chunk.id, 4)) break;
        if (!in.read(reinterpret_cast<char*>(chunk.size), 4)) break;
        long long size = chunkSize(chunk);

        if (std::memcmp(chunk.id, "fmt ", 4) == 0) {
            unsigned short fmt = 0;
            unsigned short ch = 0;
            unsigned int sr = 0;
            unsigned int br = 0;
            unsigned short blockAlign = 0;
            unsigned short bits = 0;
            in.read(reinterpret_cast<char*>(&fmt), 2);
            in.read(reinterpret_cast<char*>(&ch), 2);
            in.read(reinterpret_cast<char*>(&sr), 4);
            in.read(reinterpret_cast<char*>(&br), 4);
            in.read(reinterpret_cast<char*>(&blockAlign), 2);
            in.read(reinterpret_cast<char*>(&bits), 2);
            audioFormat = fmt;
            numChannels = ch;
            sampleRateLong = sr;
            byteRate = br;
            gotFmt = true;
            if (size >= 16) in.seekg(size - 16, std::ios::cur);
        } else if (std::memcmp(chunk.id, "data", 4) == 0) {
            dataSize = size;
            if (gotFmt) break;
            in.seekg(size, std::ios::cur);
        } else {
            if (size % 2 == 1) size += 1;
            in.seekg(size, std::ios::cur);
        }
    }

    if (!gotFmt || audioFormat != 1) {
        lastError = "Missing or unsupported fmt chunk.";
        return false;
    }

    channels = numChannels;
    sampleRate = static_cast<int>(sampleRateLong);
    if (byteRate > 0 && dataSize >= 0) {
        durationSeconds = static_cast<float>(dataSize) / static_cast<float>(byteRate);
    }

    return true;
}

float WAVDecoder::getDurationSeconds() const {
    return durationSeconds;
}

int WAVDecoder::getSampleRate() const {
    return sampleRate;
}

int WAVDecoder::getChannels() const {
    return channels;
}

AudioFormat WAVDecoder::getFormat() const {
    return AudioFormat::WAV;
}

std::string WAVDecoder::getLastError() const {
    return lastError;
}
