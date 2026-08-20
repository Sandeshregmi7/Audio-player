#pragma once

#include <string>
#include <vector>

#include "AudioDecoder.h"
#include "AudioEngine.h"
#include "Equalizer.h"
#include "Playlist.h"

class AudioPlayer {
private:
    Playlist playlist;
    AudioEngine engine;
    Equalizer equalizer;
    AudioDecoder* decoder = nullptr;
    int selectedIndex = -1;//vector is pointing to an empty file(no file conditon)
    bool autoAdvance = true;//next file or not?

    bool isAudioFile(const std::string& path) const;

public:
    ~AudioPlayer();

    bool initialize();
    void shutdown();

    void addPath(const std::string& path);
    void addFiles(const std::vector<std::string>& paths);
    void addFolder(const std::string& folder);

    void playIndex(int index);
    void playSelected();
    bool removeSelected();
    void nextTrack();
    void previousTrack();

    void play();
    void pause();
    void togglePlayPause();
    void stop();

    void seek(float seconds);
    void setVolume(float volume);
    void setBass(float db);
    void setMid(float db);
    void setTreble(float db);

    void update();

    const Playlist& getPlaylist() const { return playlist; }
    const AudioFile* getCurrentTrack() const { return playlist.getCurrentTrack(); }
    int getSelectedIndex() const { return selectedIndex; }
    void setSelectedIndex(int index) { selectedIndex = index; }
    float getVolume() const { return engine.getVolume(); }

    AudioEngine& getEngine() { return engine; }
    Equalizer& getEqualizer() { return equalizer; }
    const AudioDecoder* getDecoder() const { return decoder; }
};
