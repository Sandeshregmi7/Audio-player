cmake_minimum_required(VERSION 3.20)

project(AudioPlayer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

option(USE_RAYLIB "Build with raylib support" ON)

if(USE_RAYLIB)
    find_package(raylib QUIET)

    if(NOT raylib_FOUND)
        set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
        set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

        FetchContent_Declare(
            raylib
            GIT_REPOSITORY https://github.com/raysan5/raylib.git
            GIT_TAG 5.5
        )

        FetchContent_MakeAvailable(raylib)
    endif()
endif()

add_executable(AudioPlayer
    src/main.cpp
    src/AudioPlayer.cpp
    src/AudioEngine.cpp
    src/AudioFile.cpp
    src/Playlist.cpp
    src/Equalizer.cpp
    src/GUI.cpp
    src/AudioDecoder.cpp
    src/MP3Decoder.cpp
    src/WAVDecoder.cpp
    src/Win32Dialogs.cpp
)

target_include_directories(AudioPlayer PRIVATE include)

if(USE_RAYLIB AND TARGET raylib)
    target_compile_definitions(AudioPlayer PRIVATE AUDIO_PLAYER_HAS_RAYLIB=1)
    target_link_libraries(AudioPlayer PRIVATE raylib)
else()
    target_compile_definitions(AudioPlayer PRIVATE AUDIO_PLAYER_HAS_RAYLIB=0)
endif()

if(WIN32)
    target_link_libraries(AudioPlayer PRIVATE ole32 uuid shell32)
endif()
