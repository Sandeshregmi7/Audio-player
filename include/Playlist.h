#pragma once

#include<vector>
#include<string>
#include "AudioFile.h"

class Playlist
{
    private:
    std::vector <AudioFile> tracks;
    std::size_t currentIndex;
public:
Playlist();
void addTrack(const AudioFile& file);
bool removeTrack(std:: size_t index);
void clear();
bool isEmpty()const;
std::size_t getTrackCount()const;
std::size_t getCurrentIndex() const;
const AudioFile* getCurrentTrack() const;
const AudioFile* getTrack(std::size_t index) const;

bool nextTrack();
bool previousTrack();
void setCurrentIndex(std::size_t index);

};