#pragma once

#include <string>

// Represents a single audio track
class AudioFile {
private:
    std::string path;
    std::string name;

public:
    AudioFile() = default;
    AudioFile(const std::string& path);

    std::string getPath() const;
    std::string getName() const;
};