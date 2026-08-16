#include "Playlist.h"

Playlist::Playlist() : currentIndex(0) {}

void Playlist::addTrack(const AudioFile& file) {
    tracks.push_back(file);
}

bool Playlist::removeTrack(std::size_t index) {
    if (index >= tracks.size()) {
        return false;
    }

    tracks.erase(tracks.begin() + index);

    if (tracks.empty()) {
        currentIndex = 0;
    } else if (currentIndex >= tracks.size()) {
        currentIndex = tracks.size() - 1;
    }
    return true;
}

void Playlist::clear() {
    tracks.clear();
    currentIndex = 0;
}

bool Playlist::isEmpty() const {
    return tracks.empty();
}

std::size_t Playlist::getTrackCount() const {
    return tracks.size();
}

std::size_t Playlist::getCurrentIndex() const {
    return currentIndex;
}

const AudioFile* Playlist::getCurrentTrack() const {
    if (tracks.empty() || currentIndex >= tracks.size()) {
        return nullptr;
    }
    return &tracks[currentIndex];
}

const AudioFile* Playlist::getTrack(std::size_t index) const {
    if (index >= tracks.size()) {
        return nullptr;
    }
    return &tracks[index];
}

bool Playlist::nextTrack() {
    if (tracks.empty()) {
        return false;
    }

    currentIndex = (currentIndex + 1) % tracks.size();
    return true;
}

bool Playlist::previousTrack() {
    if (tracks.empty()) {
        return false;
    }

    if (currentIndex == 0) {
        currentIndex = tracks.size() - 1;
    } else {
        currentIndex--;
    }
    return true;
}

void Playlist::setCurrentIndex(std::size_t index) {
    if (tracks.empty()) {
        currentIndex = 0;
        return;
    }
    if (index >= tracks.size()) {
        index = tracks.size() - 1;
    }
    currentIndex = index;
}
