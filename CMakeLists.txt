cmake_minimum_required(VERSION 3.20)

project(AudioPlayer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
)

FetchContent_MakeAvailable(raylib)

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