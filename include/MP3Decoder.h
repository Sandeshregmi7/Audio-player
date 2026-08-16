#pragma once

#include "AudioDecoder.h"

class MP3Decoder : public AudioDecoder {
private:
    float durationSeconds = 0.0f;
    int sampleRate = 0;
    int channels = 0;
    int bitrate = 0;
    std::string lastError;

public:
    bool load(const std::string& filePath) override;

    float getDurationSeconds() const override;
    int getSampleRate() const override;
    int getChannels() const override;
    AudioFormat getFormat() const override;
    std::string getLastError() const override;

    int getBitrate() const;
};
