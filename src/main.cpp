#include "AudioPlayer.h"
#include "raylib.h"

int main() {
	AudioPlayer player;
	(void)player;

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
	return 0;
}
