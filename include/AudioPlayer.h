#pragma once

#include "AudioEngine.h"
#include "Equalizer.h"
#include "Playlist.h"

class AudioPlayer {
public:
	AudioPlayer() = default;

	Playlist& GetPlaylist();
	AudioEngine& GetEngine();
	Equalizer& GetEqualizer();

private:
	AudioEngine engine;
	Playlist playlist;
	Equalizer equalizer;
};
