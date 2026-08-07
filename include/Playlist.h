#pragma once

#include <vector>

#include "AudioFile.h"

class Playlist {
public:
	Playlist() = default;

	void AddTrack(const AudioFile& track);
	void Clear();
	bool IsEmpty() const;
	const std::vector<AudioFile>& GetTracks() const;

private:
	std::vector<AudioFile> tracks;
};
