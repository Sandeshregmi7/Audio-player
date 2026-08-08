#include "../include/AudioFile.h"

#include <utility>

AudioFile::AudioFile(std::string path)
	: path(std::move(path)) {
}

void AudioFile::SetPath(std::string newPath) {
	path = std::move(newPath);
}

const std::string& AudioFile::GetPath() const {
	return path;
}
