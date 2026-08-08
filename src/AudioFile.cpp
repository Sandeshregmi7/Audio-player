
#include "AudioFile.h"

AudioFile::AudioFile(const std::string& path) {
    this->path = path;

    // Extract filename from full path
    std::size_t pos = path.find_last_of("/\\");
    if (pos != std::string::npos) {
        this->name = path.substr(pos + 1);
    } else {
        this->name = path;
    }
}

std::string AudioFile::getPath() const {
    return path;
}

std::string AudioFile::getName() const {
    return name;
}