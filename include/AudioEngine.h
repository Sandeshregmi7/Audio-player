#pragma once

#include <string>

#include "raylib.h"

class AudioEngine {
private:
    bool initialized = false;
    bool loaded = false;
    bool playing = false;
    Music music{};
    std::string currentPath;
    float volume = 1.0f;

public:
    bool initialize();
    void shutdown();

    bool loadTrack(const std::string& path);
    void unload();

    void play();
    void pause();
    void togglePlayPause();
    void stop();

    void updateStream();
    void seek(float seconds);
    void setVolume(float v);

    float getVolume() const { return volume; }
    float getTimePlayed() const;
    float getDuration() const;
    bool isLoaded() const { return loaded; }
    bool isPlaying() const { return playing; }
    bool hasEnded() const;
    const std::string& getPath() const { return currentPath; }
};
