#pragma once

#include <string>

#include "AudioPlayer.h"

class GUI {
public:
    void run(AudioPlayer& player);

private:
    void drawPlaylist(AudioPlayer& player, float& scroll, double& lastClickTime, int& lastClickIndex,
                      std::string& folderInput, bool& folderFocused);
    void drawNowPlaying(AudioPlayer& player);
    void drawControls(AudioPlayer& player, bool& showEq);
};
