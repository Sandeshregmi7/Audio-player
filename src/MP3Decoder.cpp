#include "MP3Decoder.h"

#include <cstring>
#include <filesystem>
#include <fstream>

namespace {

struct Mp3Header {
    int version = 3;
    int layer = 3;
    int bitrateIndex = 0;
    int sampleRateIndex = 0;
    int bitrateKbps = 0;
    int sampleRate = 0;
    int channels = 2;
};

bool parseHeader(const unsigned char b[4], Mp3Header& h) {
    if (b[0] != 0xFF || (b[1] & 0xE0) != 0xE0) return false;

    int versionBits = (b[1] >> 3) & 0x03;
    int layerBits = (b[1] >> 1) & 0x03;
    if (versionBits == 1 || layerBits == 0) return false;

    h.version = (versionBits == 3) ? 3 : (versionBits == 2) ? 2 : 0;
    h.layer = (layerBits == 3) ? 3 : (layerBits == 2) ? 2 : 1;
    h.bitrateIndex = (b[2] >> 4) & 0x0F;
    h.sampleRateIndex = (b[2] >> 2) & 0x03;

    if (h.bitrateIndex == 0 || h.bitrateIndex == 15) return false;
    if (h.sampleRateIndex == 3) return false;

    static const int bitrateV1L1[] = { 0,32,64,96,128,160,192,224,256,288,320,352,384,416,448 };
    static const int bitrateV1L2[] = { 0,32,48,56,64,80,96,112,128,160,192,224,256,320,384 };
    static const int bitrateV1L3[] = { 0,32,40,48,56,64,80,96,112,128,160,192,224,256,320 };
    static const int bitrateV2L1[] = { 0,32,48,56,64,80,96,112,128,144,160,176,192,224,256 };
    static const int bitrateV2L23[] = { 0,8,16,24,32,40,48,56,64,80,96,112,128,144,160 };

    static const int srV1[] = { 44100, 48000, 32000 };
    static const int srV2[] = { 22050, 24000, 16000 };
    static const int srV25[] = { 11025, 12000, 8000 };

    if (h.version == 3) {
        h.sampleRate = srV1[h.sampleRateIndex];
        h.bitrateKbps = (h.layer == 3) ? bitrateV1L3[h.bitrateIndex]
                      : (h.layer == 2) ? bitrateV1L2[h.bitrateIndex]
                                       : bitrateV1L1[h.bitrateIndex];
    } else if (h.version == 2) {
        h.sampleRate = srV2[h.sampleRateIndex];
        h.bitrateKbps = (h.layer == 1) ? bitrateV2L1[h.bitrateIndex] : bitrateV2L23[h.bitrateIndex];
    } else {
        h.sampleRate = srV25[h.sampleRateIndex];
        h.bitrateKbps = (h.layer == 1) ? bitrateV2L1[h.bitrateIndex] : bitrateV2L23[h.bitrateIndex];
    }

    h.channels = ((b[3] >> 6) & 0x03) == 3 ? 1 : 2;
    return true;
}

long long id3v2TagSize(std::ifstream& in) {
    char tag[10];
    if (in.read(tag, 10) && std::memcmp(tag, "ID3", 3) == 0) {
        long long size = 0;
        for (int i = 0; i < 4; ++i) {
            size = (size << 7) | static_cast<unsigned char>(tag[6 + i]);
        }
        return size + 10;
    }
    return 0;
}

}  // namespace

bool MP3Decoder::load(const std::string& filePath) {
    durationSeconds = 0.0f;
    sampleRate = 0;
    channels = 0;
    bitrate = 0;
    lastError.clear();

    if (!std::filesystem::exists(filePath)) {
        lastError = "File does not exist.";
        return false;
    }
    if (std::filesystem::path(filePath).extension() != ".mp3") {
        lastError = "This is not an MP3 file.";
        return false;
    }

    std::ifstream in(filePath, std::ios::binary);
    if (!in) {
        lastError = "Could not open file.";
        return false;
    }

    in.seekg(0, std::ios::end);
    long long fileSize = in.tellg();
    in.seekg(0, std::ios::beg);

    long long offset = id3v2TagSize(in);
    if (offset >= fileSize) {
        lastError = "File has no audio frames.";
        return false;
    }

    unsigned char b[4];
    Mp3Header first{};
    bool found = false;

    for (long long pos = offset; pos < fileSize - 4; ++pos) {
        in.seekg(pos, std::ios::beg);
        if (!in.read(reinterpret_cast<char*>(b), 4)) break;
        if (parseHeader(b, first)) {
            found = true;
            offset = pos;
            break;
        }
    }

    if (!found) {
        lastError = "No valid MPEG audio frames found.";
        return false;
    }

    sampleRate = first.sampleRate;
    channels = first.channels;
    bitrate = first.bitrateKbps;

    if (bitrate > 0) {
        long long audioBytes = fileSize - offset;
        durationSeconds = static_cast<float>(audioBytes) * 8.0f / (static_cast<float>(bitrate) * 1000.0f);
    }

    return true;
}

float MP3Decoder::getDurationSeconds() const {
    return durationSeconds;
}

int MP3Decoder::getSampleRate() const {
    return sampleRate;
}

int MP3Decoder::getChannels() const {
    return channels;
}

AudioFormat MP3Decoder::getFormat() const {
    return AudioFormat::MP3;
}

std::string MP3Decoder::getLastError() const {
    return lastError;
}

int MP3Decoder::getBitrate() const {
    return bitrate;
}
