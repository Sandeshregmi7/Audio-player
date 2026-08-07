cmake_minimum_required(VERSION 3.20)

project(AudioPlayer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(AudioPlayer
    src/main.cpp
    src/AudioPlayer.cpp
    src/AudioEngine.cpp
    src/AudioFile.cpp
    src/Playlist.cpp
    src/Equalizer.cpp
    src/GUI.cpp
)

target_include_directories(AudioPlayer PRIVATE include)
target_link_libraries(AudioPlayer PRIVATE raylib)