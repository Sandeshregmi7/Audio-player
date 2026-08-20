#include "GUI.h"

#include <algorithm>
#include <cstdio>
#include <cmath>
#include <string>
#include <vector>

#include "raylib.h"

namespace {

const int SW = 1400;
const int SH = 850;
const int SIDEBAR_W = 480;

const Color BG = {22, 22, 28, 255};
const Color PANEL = {32, 32, 42, 255};
const Color ACCENT = {235, 120, 75, 255};
const Color TEXT = {235, 235, 235, 255};
const Color MUTED = {150, 150, 160, 255};
const Color SEL = {70, 80, 130, 255};
const Color BTN = {70, 70, 88, 255};
const Color BTN_HOVER = {95, 95, 118, 255};
const Color BTN_DISABLED = {45, 45, 58, 255};
const Color TRACK = {52, 52, 66, 255};
const Color BORDER = {60, 60, 78, 255};

bool mouseIn(Rectangle r) {
    return CheckCollisionPointRec(GetMousePosition(), r);
}

bool drawButton(Rectangle r, const char* text, bool enabled = true) {
    Color base = enabled ? (mouseIn(r) ? BTN_HOVER : BTN) : BTN_DISABLED;
    DrawRectangleRec(r, base);
    DrawRectangleLinesEx(r, 1, enabled ? BORDER : BTN_DISABLED);
    int tw = MeasureText(text, 18);
    DrawText(text, static_cast<int>(r.x + (r.width - tw) / 2.0f),
             static_cast<int>(r.y + (r.height - 14) / 2.0f), 18,
             enabled ? TEXT : MUTED);
    return enabled && mouseIn(r) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

float drawSlider(Rectangle r, float value, float minV, float maxV) {
    if (maxV <= minV) return value;
    DrawRectangleRec(r, TRACK);

    float frac = (value - minV) / (maxV - minV);
    if (frac < 0.0f) frac = 0.0f;
    if (frac > 1.0f) frac = 1.0f;

    if (mouseIn(r) && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        frac = (GetMouseX() - r.x) / r.width;
        if (frac < 0.0f) frac = 0.0f;
        if (frac > 1.0f) frac = 1.0f;
        value = minV + frac * (maxV - minV);
    }

    DrawRectangleRec({r.x, r.y, r.width * frac, r.height}, ACCENT);
    float hx = r.x + r.width * frac;
    DrawCircle(static_cast<int>(hx), static_cast<int>(r.y + r.height / 2.0f), 7, RAYWHITE);
    return value;
}

float drawVSlider(Rectangle r, float value, float minV, float maxV) {
    if (maxV <= minV) return value;
    DrawRectangleRec(r, TRACK);

    float frac = (value - minV) / (maxV - minV);
    if (frac < 0.0f) frac = 0.0f;
    if (frac > 1.0f) frac = 1.0f;

    if (mouseIn(r) && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        frac = 1.0f - (GetMouseY() - r.y) / r.height;
        if (frac < 0.0f) frac = 0.0f;
        if (frac > 1.0f) frac = 1.0f;
        value = minV + frac * (maxV - minV);
    }

    float fillH = r.height * frac;
    DrawRectangleRec({r.x, r.y + r.height - fillH, r.width, fillH}, ACCENT);
    float hy = r.y + r.height - r.height * frac;
    DrawCircle(static_cast<int>(r.x + r.width / 2.0f), static_cast<int>(hy), 7, RAYWHITE);
    return value;
}

std::string formatTime(float seconds) {
    int total = static_cast<int>(seconds);
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%d:%02d", total / 60, total % 60);
    return std::string(buf);
}

const char* formatName(AudioFormat f) {
    switch (f) {
        case AudioFormat::WAV: return "WAV";
        case AudioFormat::MP3: return "MP3";
        default: return "Unknown";
    }
}

std::string fitText(const char* text, int maxWidth, int fontSize) {
    std::string s = text;
    if (MeasureText(text, fontSize) <= maxWidth) return s;
    while (!s.empty() && MeasureText((s + "...").c_str(), fontSize) > maxWidth) s.pop_back();
    return s + "...";
}

}  // namespace

void GUI::run(AudioPlayer& player) {
    InitWindow(SW, SH, "OOP Audio Player");
    SetTargetFPS(60);

    float scroll = 0.0f;
    double lastClickTime = 0.0;
    int lastClickIndex = -1;
    bool showEq = false;
    std::string folderInput;
    bool folderFocused = false;

    while (!WindowShouldClose()) {
        if (IsFileDropped()) {
            FilePathList list = LoadDroppedFiles();
            for (unsigned int i = 0; i < list.count; i++) {
                if (list.paths[i]) player.addPath(list.paths[i]);
            }
            UnloadDroppedFiles(list);
        }

        if (IsKeyPressed(KEY_SPACE)) player.togglePlayPause();
        if (IsKeyPressed(KEY_LEFT)) player.previousTrack();
        if (IsKeyPressed(KEY_RIGHT)) player.nextTrack();
        if (IsKeyPressed(KEY_UP)) {
            int idx = std::max(0, player.getSelectedIndex() - 1);
            player.setSelectedIndex(idx);
        }
        if (IsKeyPressed(KEY_DOWN)) {
            int maxIdx = static_cast<int>(player.getPlaylist().getTrackCount()) - 1;
            player.setSelectedIndex(std::min(maxIdx, player.getSelectedIndex() + 1));
        }
        if (IsKeyPressed(KEY_ENTER)) player.playSelected();
        if (IsKeyPressed(KEY_DELETE)) player.removeSelected();
        if (IsKeyPressed(KEY_E)) showEq = !showEq;
        if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD)) player.setVolume(player.getVolume() + 0.05f);
        if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT)) player.setVolume(player.getVolume() - 0.05f);
        if (IsKeyPressed(KEY_S)) player.stop();

        player.update();

        BeginDrawing();
        ClearBackground(BG);
        drawPlaylist(player, scroll, lastClickTime, lastClickIndex, folderInput, folderFocused);
        drawNowPlaying(player);
        drawControls(player, showEq);
        EndDrawing();
    }

    CloseWindow();
}

void GUI::drawPlaylist(AudioPlayer& player, float& scroll, double& lastClickTime, int& lastClickIndex,
                       std::string& folderInput, bool& folderFocused) {
    Rectangle side = {0, 0, static_cast<float>(SIDEBAR_W), static_cast<float>(SH)};
    DrawRectangleRec(side, PANEL);
    DrawRectangleLinesEx(side, 1, BORDER);

    DrawText("PLAYLIST", 14, 12, 26, TEXT);
    DrawText(TextFormat("%d tracks", player.getPlaylist().getTrackCount()),
             SIDEBAR_W - 120, 20, 18, MUTED);

    Rectangle folderBox = {12, 50, static_cast<float>(SIDEBAR_W - 24), 36};
    DrawRectangleRec(folderBox, folderFocused ? SEL : TRACK);
    DrawRectangleLinesEx(folderBox, 1, BORDER);
    DrawText(fitText(folderInput.empty() ? "Type folder path..." : folderInput.c_str(),
                     static_cast<int>(folderBox.width - 20), 18).c_str(),
             static_cast<int>(folderBox.x) + 10, static_cast<int>(folderBox.y) + 9, 18,
             folderInput.empty() ? MUTED : TEXT);

    if (mouseIn(folderBox) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        folderFocused = true;
    } else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        folderFocused = false;
    }

    if (folderFocused) {
        int c = GetCharPressed();
        while (c > 0) {
            if (c >= 32 && c <= 126) folderInput.push_back(static_cast<char>(c));
            c = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !folderInput.empty()) folderInput.pop_back();
    }

    Rectangle loadBtn = {12, 95, static_cast<float>(SIDEBAR_W - 24), 32};
    if (drawButton(loadBtn, "Load Folder", !folderInput.empty())) {
        player.addPath(folderInput);
        folderInput.clear();
    }

    Rectangle removeBtn = {12, 135, static_cast<float>((SIDEBAR_W - 36) / 2), 32};
    Rectangle clearBtn = {removeBtn.x + removeBtn.width + 12, 135, removeBtn.width, 32};
    if (drawButton(removeBtn, "Remove", player.getSelectedIndex() >= 0)) {
        player.removeSelected();
    }
    if (drawButton(clearBtn, "Clear", player.getPlaylist().getTrackCount() > 0)) {
        while (player.getPlaylist().getTrackCount() > 0) {
            player.setSelectedIndex(0);
            player.removeSelected();
        }
    }

    const int rowH = 32;
    const int top = 175;
    const int bottom = SH - 8;
    const int count = static_cast<int>(player.getPlaylist().getTrackCount());

    float wheel = GetMouseWheelMove();
    if (wheel != 0.0f) scroll -= wheel * 30.0f;
    float maxScroll = std::max(0.0f, static_cast<float>(count * rowH - (bottom - top)));
    if (scroll < 0.0f) scroll = 0.0f;
    if (scroll > maxScroll) scroll = maxScroll;

    const int curIdx = static_cast<int>(player.getPlaylist().getCurrentIndex());
    for (int i = 0; i < count; i++) {
        float y = top + i * rowH - scroll;
        if (y < top - rowH || y > bottom) continue;

        Rectangle row = {8, y, static_cast<float>(SIDEBAR_W - 16), static_cast<float>(rowH - 4)};
        if (i == player.getSelectedIndex()) {
            DrawRectangleRec(row, SEL);
        } else if (i == curIdx && player.getEngine().isLoaded()) {
            DrawRectangleRec(row, {58, 58, 78, 255});
        }

        const AudioFile* t = player.getPlaylist().getTrack(i);
        if (!t) continue;

        bool isCurrent = i == curIdx && player.getEngine().isLoaded();
        int nameX = static_cast<int>(row.x) + (isCurrent ? 26 : 10);
        DrawText(t->getName().c_str(), nameX, static_cast<int>(row.y) + 7, 16,
                 isCurrent ? (Color){255, 210, 180, 255} : TEXT);

        if (isCurrent) {
            Vector2 p1 = {row.x + 10, row.y + 6};
            Vector2 p2 = {row.x + 10, row.y + row.height - 6};
            Vector2 p3 = {row.x + 22, row.y + row.height / 2.0f};
            DrawTriangle(p1, p2, p3, player.getEngine().isPlaying() ? ACCENT : MUTED);
        }

        if (mouseIn(row) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (i == lastClickIndex && (GetTime() - lastClickTime) < 0.35) {
                player.playIndex(i);
                lastClickIndex = -1;
            } else {
                player.setSelectedIndex(i);
                lastClickIndex = i;
                lastClickTime = GetTime();
            }
        }
    }

    if (count * rowH > bottom - top) {
        float viewH = static_cast<float>(bottom - top);
        float contentH = static_cast<float>(count * rowH);
        float sbH = viewH * viewH / contentH;
        float sbY = top + (maxScroll > 0.0f ? scroll * (viewH - sbH) / maxScroll : 0.0f);
        DrawRectangleRec({static_cast<float>(SIDEBAR_W - 6), sbY, 4, sbH}, MUTED);
    }
}

void GUI::drawNowPlaying(AudioPlayer& player) {
    const int x = SIDEBAR_W + 30;
    const AudioFile* cur = player.getCurrentTrack();

    DrawText("NOW PLAYING", x, 20, 22, MUTED);

    if (cur) {
        DrawText(fitText(cur->getName().c_str(), SW - x - 30, 32).c_str(), x, 52, 32, TEXT);

        const AudioDecoder* dec = player.getDecoder();
        if (dec) {
            DrawText(TextFormat("%s  |  %d Hz  |  %d ch  |  %.1f s",
                                formatName(dec->getFormat()),
                                dec->getSampleRate(),
                                dec->getChannels(),
                                dec->getDurationSeconds()),
                     x, 96, 16, MUTED);
        } else {
            DrawText("Metadata not available", x, 96, 16, MUTED);
        }
        DrawText(fitText(cur->getPath().c_str(), SW - x - 30, 16).c_str(), x, 120, 16, MUTED);
    } else {
        DrawText("No track loaded. Type a folder path or drag & drop music here.",
                 x, 52, 22, TEXT);
        DrawText("Shortcuts: Space=Play/Pause  Left/Right=Prev/Next  E=Equalizer  +/-=Volume  S=Stop",
                 x, 148, 16, MUTED);
    }
}

void GUI::drawControls(AudioPlayer& player, bool& showEq) {
    const int x = SIDEBAR_W + 30;
    AudioEngine& engine = player.getEngine();
    const bool loaded = engine.isLoaded();

    const float duration = loaded ? engine.getDuration() : 0.0f;
    const float played = loaded ? engine.getTimePlayed() : 0.0f;

    DrawText("PLAYBACK", x, 190, 22, MUTED);

    Rectangle seekBar = {static_cast<float>(x), 228, 720, 12};
    float newPlayed = drawSlider(seekBar, played, 0.0f, duration > 0.0f ? duration : 1.0f);
    if (loaded && duration > 0.0f && std::abs(newPlayed - played) > 0.001f) {
        player.seek(newPlayed);
    }
    DrawText(formatTime(played).c_str(), x, 248, 18, TEXT);
    DrawText(formatTime(duration).c_str(), x + 720 - 52, 248, 18, TEXT);

    const int cy = 290;
    Rectangle prevBtn = {static_cast<float>(x), static_cast<float>(cy), 80, 38};
    Rectangle playBtn = {static_cast<float>(x + 90), static_cast<float>(cy), 100, 38};
    Rectangle nextBtn = {static_cast<float>(x + 200), static_cast<float>(cy), 80, 38};
    Rectangle stopBtn = {static_cast<float>(x + 290), static_cast<float>(cy), 80, 38};
    Rectangle eqBtn = {static_cast<float>(x + 380), static_cast<float>(cy), 100, 38};

    if (drawButton(prevBtn, "Prev", loaded)) player.previousTrack();
    if (drawButton(playBtn, engine.isPlaying() ? "Pause" : "Play", loaded)) player.togglePlayPause();
    if (drawButton(nextBtn, "Next", loaded)) player.nextTrack();
    if (drawButton(stopBtn, "Stop", loaded)) player.stop();
    if (drawButton(eqBtn, showEq ? "EQ: On" : "EQ: Off")) showEq = !showEq;

    const int vy = 352;
    DrawText("Volume", x, vy, 18, TEXT);
    float vol = drawSlider({static_cast<float>(x + 80), static_cast<float>(vy + 5), 280, 10},
                           player.getVolume(), 0.0f, 1.0f);
    player.setVolume(vol);
    DrawText(TextFormat("%d%%", static_cast<int>(player.getVolume() * 100.0f)),
             x + 380, vy, 18, MUTED);

    if (showEq) {
        int eqY = 430;
        DrawText("EQUALIZER", x, eqY, 22, MUTED);
        eqY += 36;

        const float bandW = 72.0f;
        const float bandH = 180.0f;
        const char* names[3] = { "Bass", "Mid", "Treble" };
        float values[3] = {
            player.getEqualizer().getBass(),
            player.getEqualizer().getMid(),
            player.getEqualizer().getTreble()
        };

        for (int i = 0; i < 3; i++) {
            Rectangle r = {static_cast<float>(x + i * 100), static_cast<float>(eqY), bandW, bandH};
            values[i] = drawVSlider(r, values[i], -12.0f, 12.0f);
            DrawText(TextFormat("%+.1f", values[i]),
                     static_cast<int>(r.x + 8), eqY + static_cast<int>(bandH) + 10, 16, TEXT);
            DrawText(names[i], static_cast<int>(r.x + 20), eqY + static_cast<int>(bandH) + 32, 17, MUTED);
        }

        player.setBass(values[0]);
        player.setMid(values[1]);
        player.setTreble(values[2]);
    }
}
