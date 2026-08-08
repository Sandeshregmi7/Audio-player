#include <iostream>
#include "AudioFile.h"

int main() {
    AudioFile song("C:/Music/test.mp3");

    std::cout << "Path: " << song.getPath() << std::endl;
    std::cout << "Name: " << song.getName() << std::endl;

    return 0;
}
