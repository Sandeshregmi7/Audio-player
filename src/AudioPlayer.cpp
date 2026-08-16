#include "AudioPlayer.h"

#include <filesystem>

#include "MP3Decoder.h"
#include "WAVDecoder.h"

namespace {

std::string toLower(const std::string& text) {
    std::string result = text;
    for (int i = 0; i < (int)result.size(); i++) {
        if (result[i] >= 'A' && result[i] <= 'Z') result[i] += 32;
    }
    return result;
}

std::string getExtension(const std::string& path) {
    std::size_t pos = path.find_last_of('.');
    if (pos == std::string::npos) return "";
    return toLower(path.substr(pos));
}

}  // namespace

bool AudioPlayer::isAudioFile(const std::string& path) const {
    std::string ext = getExtension(path);
    return ext == ".mp3" || ext == ".wav" || ext == ".ogg" || ext == ".flac";
}

AudioPlayer::~AudioPlayer() {
    delete decoder;
}

bool AudioPlayer::initialize() {
    if (!engine.initialize()) return false;
    equalizer.setSampleRate(44100.0f);
    equalizer.attach();
    return true;
}

void AudioPlayer::shutdown() {
    equalizer.detach();
    engine.shutdown();
}

void AudioPlayer::addPath(const std::string& path) {
    std::error_code ec;
    if (std::filesystem::is_directory(path, ec)) {
        addFolder(path);
        return;
    }
    if (isAudioFile(path)) playlist.addTrack(AudioFile(path));
}

void AudioPlayer::addFiles(const std::vector<std::string>& paths) {
    for (const std::string& p : paths) addPath(p);
}

void AudioPlayer::addFolder(const std::string& folder) {
    std::error_code ec;
    std::filesystem::recursive_directory_iterator it(
        folder, std::filesystem::directory_options::skip_permission_denied, ec);
    std::filesystem::recursive_directory_iterator end;
    for (; it != end; it.increment(ec)) {
        if (!it->is_regular_file(ec)) continue;
        std::string p = it->path().string();
        if (isAudioFile(p)) playlist.addTrack(AudioFile(p));
    }
}

void AudioPlayer::playIndex(int index) {
    const AudioFile* track = playlist.getTrack(index);
    if (!track) return;

    playlist.setCurrentIndex(static_cast<std::size_t>(index));
    selectedIndex = index;

    delete decoder;
    decoder = nullptr;

    std::string ext = getExtension(track->getPath());
    if (ext == ".wav") decoder = new WAVDecoder();
    else if (ext == ".mp3") decoder = new MP3Decoder();

    if (decoder) decoder->load(track->getPath());
    if (engine.loadTrack(track->getPath())) engine.play();
}

void AudioPlayer::playSelected() {
    if (selectedIndex < 0) return;
    playIndex(selectedIndex);
}

bool AudioPlayer::removeSelected() {
    if (selectedIndex < 0) return false;
    if (selectedIndex >= static_cast<int>(playlist.getTrackCount())) return false;

    bool wasCurrent = selectedIndex == static_cast<int>(playlist.getCurrentIndex());
    bool removed = playlist.removeTrack(static_cast<std::size_t>(selectedIndex));
    if (!removed) return false;

    if (wasCurrent) {
        engine.stop();
        engine.unload();
        delete decoder;
        decoder = nullptr;
    }

    int count = static_cast<int>(playlist.getTrackCount());
    if (selectedIndex >= count) selectedIndex = count - 1;
    return true;
}

void AudioPlayer::nextTrack() {
    if (playlist.getTrackCount() == 0) return;
    if (playlist.nextTrack()) playIndex(static_cast<int>(playlist.getCurrentIndex()));
}

void AudioPlayer::previousTrack() {
    if (playlist.getTrackCount() == 0) return;
    if (playlist.previousTrack()) playIndex(static_cast<int>(playlist.getCurrentIndex()));
}

void AudioPlayer::play() {
    engine.play();
}

void AudioPlayer::pause() {
    engine.pause();
}

void AudioPlayer::togglePlayPause() {
    engine.togglePlayPause();
}

void AudioPlayer::stop() {
    engine.stop();
}

void AudioPlayer::seek(float seconds) {
    engine.seek(seconds);
}

void AudioPlayer::setVolume(float volume) {
    engine.setVolume(volume);
}

void AudioPlayer::setBass(float db) {
    equalizer.setBass(db);
}

void AudioPlayer::setMid(float db) {
    equalizer.setMid(db);
}

void AudioPlayer::setTreble(float db) {
    equalizer.setTreble(db);
}

void AudioPlayer::update() {
    if (!engine.isLoaded()) return;
    engine.updateStream();
    if (autoAdvance && engine.hasEnded()) nextTrack();
}
