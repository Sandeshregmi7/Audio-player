#include <iostream>

#include "AudioPlayer.h"
#include "GUI.h"

int main() {
    AudioPlayer player;
    if (!player.initialize()) {
        std::cerr << "Failed to initialize audio device.\n";
        return 1;
    }

    GUI gui;
    gui.run(player);
    
    player.shutdown();
    return 0;
}
