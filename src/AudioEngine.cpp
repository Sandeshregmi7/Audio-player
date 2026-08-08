#include "../include/AudioEngine.h"

void AudioEngine::Load(const AudioFile& file) {
	loadedFile = file;
	playing = false;
}

void AudioEngine::Play() {
	playing = true;
}

void AudioEngine::Pause() {
	playing = false;
}

void AudioEngine::Stop() {
	playing = false;
}

bool AudioEngine::IsPlaying() const {
	return playing;
}

void AudioEngine::SetVolume(float newVolume) {
	volume = newVolume;
}

float AudioEngine::GetVolume() const {
	return volume;
}

const std::string& AudioEngine::GetLoadedPath() const {
	return loadedFile.GetPath();
}
