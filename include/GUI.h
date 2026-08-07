#pragma once

class AudioPlayer;

class GUI {
public:
	GUI() = default;

	void Draw(const AudioPlayer& player);
};
