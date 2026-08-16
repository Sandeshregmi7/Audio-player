#pragma once

#include <memory>
#include <string>

enum class AudioFormat {
    Unknown,
    WAV,
    MP3
};

class AudioDecoder {
public:
    virtual ~AudioDecoder() = default;

    virtual bool load(const std::string& filePath) = 0;
    virtual float getDurationSeconds() const = 0;
    virtual int getSampleRate() const = 0;
    virtual int getChannels() const = 0;
    virtual AudioFormat getFormat() const = 0;
    virtual std::string getLastError() const = 0;

    static std::unique_ptr<AudioDecoder> create(const std::string& filePath);
};