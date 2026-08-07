#pragma once

#include <string>

#include "AudioFile.h"

class AudioEngine {
public:
	AudioEngine() = default;

	void Load(const AudioFile& file);
	void Play();
	void Pause();
	void Stop();
	bool IsPlaying() const;
	void SetVolume(float volume);
	float GetVolume() const;
	const std::string& GetLoadedPath() const;

private:
	AudioFile loadedFile;
	float volume = 1.0f;
	bool playing = false;
};
