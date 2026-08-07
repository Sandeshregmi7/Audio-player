#pragma once

#include <string>

class AudioFile {
public:
	AudioFile() = default;
	explicit AudioFile(std::string path);

	void SetPath(std::string path);
	const std::string& GetPath() const;

private:
	std::string path;
};
