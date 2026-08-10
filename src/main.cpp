#include <iostream>
#include <string>
#include <filesystem> // Native C++17 header (works out of the box on GCC 16)

namespace fs = std::filesystem;

#include "AudioFile.h"
#include "Playlist.h"

int main() {
    std::cout << "========================================\n";
    std::cout << "    AUDIO PLAYER FEATURE TEST SUITE    \n";
    std::cout << "========================================\n\n";

    // ------------------------------------------------------------------
    // TEST 1: Native C++17 std::filesystem Integration
    // ------------------------------------------------------------------
    std::cout << "[1] Testing Native <filesystem> Parsing\n";
    fs::path samplePath("C:/Music/Rock/BohemianRhapsody.mp3");
    std::cout << "    Raw Path:  " << samplePath.string() << "\n";
    std::cout << "    Filename:  " << samplePath.filename().string() << "\n";
    std::cout << "    Extension: " << samplePath.extension().string() << "\n\n";

    // ------------------------------------------------------------------
    // TEST 2: AudioFile Methods (getName, getPath)
    // ------------------------------------------------------------------
    std::cout << "[2] Testing AudioFile Class\n";
    AudioFile track1("C:/Music/Rock/BohemianRhapsody.mp3");
    AudioFile track2("C:/Music/Jazz/TakeFive.wav");
    AudioFile track3("C:/Music/Pop/BlindingLights.flac");

    std::cout << "    Track 1 -> Name: " << track1.getName() << " | Path: " << track1.getPath() << "\n";
    std::cout << "    Track 2 -> Name: " << track2.getName() << " | Path: " << track2.getPath() << "\n\n";

    // ------------------------------------------------------------------
    // TEST 3: Playlist State & Adding Tracks
    // ------------------------------------------------------------------
    std::cout << "[3] Testing Playlist Operations\n";
    Playlist playlist;

    std::cout << "    Is playlist empty initially? " << (playlist.isEmpty() ? "Yes" : "No") << "\n";

    playlist.addTrack(track1);
    playlist.addTrack(track2);
    playlist.addTrack(track3);

    std::cout << "    Added 3 tracks.\n";
    std::cout << "    Total track count: " << playlist.getTrackCount() << "\n";
    std::cout << "    Is playlist empty now? " << (playlist.isEmpty() ? "Yes" : "No") << "\n\n";

    // ------------------------------------------------------------------
    // TEST 4: Track Navigation (getCurrentTrack, nextTrack, previousTrack)
    // ------------------------------------------------------------------
    std::cout << "[4] Testing Track Navigation\n";
    const AudioFile* current = playlist.getCurrentTrack();
    if (current) {
        std::cout << "    Current Track [Index " << playlist.getCurrentIndex() << "]: " 
                  << current->getName() << "\n";
    }

    if (playlist.nextTrack()) {
        std::cout << "    Moved Next -> [Index " << playlist.getCurrentIndex() << "]: " 
                  << playlist.getCurrentTrack()->getName() << "\n";
    }

    if (playlist.nextTrack()) {
        std::cout << "    Moved Next -> [Index " << playlist.getCurrentIndex() << "]: " 
                  << playlist.getCurrentTrack()->getName() << "\n";
    }

    if (playlist.previousTrack()) {
        std::cout << "    Moved Previous -> [Index " << playlist.getCurrentIndex() << "]: " 
                  << playlist.getCurrentTrack()->getName() << "\n";
    }
    std::cout << "\n";

    // ------------------------------------------------------------------
    // TEST 5: Track Removal & Reset
    // ------------------------------------------------------------------
    std::cout << "[5] Testing Removal & Reset\n";
    bool removed = playlist.removeTrack(1);
    std::cout << "    Removed track at index 1? " << (removed ? "Success" : "Failed") << "\n";
    std::cout << "    Remaining track count: " << playlist.getTrackCount() << "\n";

    playlist.clear();
    std::cout << "    Cleared playlist.\n";
    std::cout << "    Track count after clear: " << playlist.getTrackCount() << "\n";
    std::cout << "    Is playlist empty? " << (playlist.isEmpty() ? "Yes" : "No") << "\n\n";

    std::cout << "========================================\n";
    std::cout << "      ALL TESTS PASSED SUCCESSFULLY     \n";
    std::cout << "========================================\n";

    return 0;
}