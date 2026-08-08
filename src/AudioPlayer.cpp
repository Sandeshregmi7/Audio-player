#include "../include/AudioPlayer.h"

Playlist& AudioPlayer::GetPlaylist() {
	return playlist;
}

AudioEngine& AudioPlayer::GetEngine() {
	return engine;
}

Equalizer& AudioPlayer::GetEqualizer() {
	return equalizer;
}
