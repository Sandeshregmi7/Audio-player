#include "WAVDecoder.h"
#include <filesystem>

bool WAVDecoder::load(const std::string& filePath) {
    if (!std::filesystem::exists(filePath)) {
        lastError = "File does not exist.";
        return false;
    }

    if (std::filesystem::path(filePath).extension() != ".wav") {
        lastError = "This is not a WAV file.";
        return false;
    }

    // Real WAV header reading comes next.
    durationSeconds = 0.0f;
    sampleRate = 0;
    channels = 0;
    lastError.clear();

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