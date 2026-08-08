#include "../include/Playlist.h"

void Playlist::AddTrack(const AudioFile& track) {
	tracks.push_back(track);
}

void Playlist::Clear() {
	tracks.clear();
}

bool Playlist::IsEmpty() const {
	return tracks.empty();
}

const std::vector<AudioFile>& Playlist::GetTracks() const {
	return tracks;
}
