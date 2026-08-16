#include "AudioEngine.h"

#include <filesystem>

bool AudioEngine::initialize() {
    InitAudioDevice();
    initialized = IsAudioDeviceReady();
    return initialized;
}

void AudioEngine::shutdown() {
    if (loaded) unload();
    if (initialized) CloseAudioDevice();
    initialized = false;
}

bool AudioEngine::loadTrack(const std::string& path) {
    if (loaded) unload();
    if (!initialized) return false;
    if (path.empty() || !std::filesystem::exists(path)) return false;

    Music m = LoadMusicStream(path.c_str());
    if (m.frameCount == 0) {
        UnloadMusicStream(m);
        return false;
    }

    music = m;
    currentPath = path;
    loaded = true;
    playing = false;
    SetMusicVolume(music, volume);
    return true;
}

void AudioEngine::unload() {
    if (!loaded) return;
    StopMusicStream(music);
    UnloadMusicStream(music);
    loaded = false;
    playing = false;
    currentPath.clear();
}

void AudioEngine::play() {
    if (!loaded || playing) return;
    if (IsMusicStreamPlaying(music)) {
        playing = true;
        return;
    }

    float played = GetMusicTimePlayed(music);
    float length = GetMusicTimeLength(music);
    if (played > 0.0f && played < length - 0.05f) {
        ResumeMusicStream(music);
    } else {
        PlayMusicStream(music);
    }
    playing = true;
}

void AudioEngine::pause() {
    if (!loaded) return;
    PauseMusicStream(music);
    playing = false;
}

void AudioEngine::togglePlayPause() {
    if (playing) pause();
    else play();
}

void AudioEngine::stop() {
    if (!loaded) return;
    StopMusicStream(music);
    playing = false;
}

void AudioEngine::updateStream() {
    if (!loaded) return;
    UpdateMusicStream(music);
}

void AudioEngine::seek(float seconds) {
    if (!loaded) return;
    float length = GetMusicTimeLength(music);
    if (seconds < 0.0f) seconds = 0.0f;
    if (seconds > length) seconds = length;
    SeekMusicStream(music, seconds);
}

void AudioEngine::setVolume(float v) {
    volume = v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
    if (loaded) SetMusicVolume(music, volume);
}

float AudioEngine::getTimePlayed() const {
    if (!loaded) return 0.0f;
    return GetMusicTimePlayed(music);
}

float AudioEngine::getDuration() const {
    if (!loaded) return 0.0f;
    return GetMusicTimeLength(music);
}

bool AudioEngine::hasEnded() const {
    if (!loaded) return false;
    float length = GetMusicTimeLength(music);
    if (length <= 0.0f) return false;
    return playing && !IsMusicStreamPlaying(music) && GetMusicTimePlayed(music) >= length - 0.05f;
}
