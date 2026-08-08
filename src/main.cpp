#include "../include/AudioPlayer.h"

#if defined(AUDIO_PLAYER_HAS_RAYLIB) && AUDIO_PLAYER_HAS_RAYLIB && __has_include("raylib.h")
#include "raylib.h"
#endif

#include <iostream>

int main()
 {
	AudioPlayer player;
	(void)player;

#if defined(AUDIO_PLAYER_HAS_RAYLIB) && AUDIO_PLAYER_HAS_RAYLIB
	InitWindow(2000, 1000, "Audio Player");
	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(RAYWHITE);
		DrawText("Audio Player", 20, 20, 24, DARKGRAY);
		DrawText("Project skeleton is ready.", 20, 55, 18, GRAY);
		EndDrawing();
	}

	CloseWindow();
#else
	std::cout << "Audio Player skeleton is ready." << std::endl;
#endif
	return 0;
}
