#pragma once

#include <string>

enum class AudioFormat {
    Unknown,
    WAV,
    MP3
};

class AudioDecoder {
public:
    virtual ~AudioDecoder() = default;

    // Loads and validates an audio file.
    virtual bool load(const std::string& filePath) = 0;

    // Information available after a successful load.
    virtual float getDurationSeconds() const = 0;
    virtual int getSampleRate() const = 0;
    virtual int getChannels() const = 0;
    virtual AudioFormat getFormat() const = 0;

    virtual std::string getLastError() const = 0;
};