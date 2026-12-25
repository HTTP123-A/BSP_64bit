// film.h - the films of the game (Bink files): logos, intro, the background of the main menu, films before and after missions.
//
// A film object is built from three parts, as the compiler of the game laid them out:
//   Film         what every film has: the open Bink film, volume, clock. Both halves below share this one part, it lies at the end
//   FilmFile     the half that opens the file and sets the volume
//   FilmPicture  the half that decodes into a texture
//   DrawnFilm    both halves; the only kind the game makes (737730)
// The functions in the class table are called with the address of the Film; filmOf() finds the Film from a half, fileAt()/pictureAt() the half from the address a function gets.
#pragma once
#include "../menu.h"

namespace menu::film {
struct BinkFilm { u32 width, height, frameCount, frame; };                // the start of what the Bink library keeps of an open film; frame counts from 1
struct BinkClock { u32 frame, framesPerSecond, secondsDivisor, unused[11]; };                               // BINKREALTIME: a film runs at framesPerSecond / secondsDivisor
static_assert(sizeof(BinkClock) == 0x38);

struct Film {
    u32 table;
    Ref<BinkFilm> bink;                                                   // null = closed
    u8 isRunning, isOver, repeats, unknown0B;
    float volume, wantedVolume;                                           // update() (A4CD70) moves volume towards wantedVolume ...
    float volumeDelay;                                                    // ... once these seconds have passed
    float clock;                                                          // seconds of the film that have been shown
    float secondsPerFrame;                                                // 0 = not asked yet
    String name;                                                          // for the log
};
AT_OFFSET(Film, volume, 0xC); AT_OFFSET(Film, secondsPerFrame, 0x1C); static_assert(sizeof(Film) == 0x28);
enum FilmFunction { kSetLoudness = 1, kSeek = 6 };                        // places in the class table

struct Texture { u32 table, users; };
enum TextureFunction { kTopSurface = 12, kUnlock = 14 };
struct Surface { u32 table, users; };
enum SurfaceFunction { kLock = 11 };
struct Locked { s32 bytesPerRow; u32 pixels; };

struct Places { s32 unused, film; };                                      // the compiler's note of a half: where the Film lies, counted from this half
struct FilmFile { Ref<const Places> places; };
struct FilmPicture { Ref<const Places> places; Ref<Texture> texture; };
template <class Half> Film* filmOf(Half* half) { return reinterpret_cast<Film*>(reinterpret_cast<u8*>(half) + half->places->film); }

struct DrawnFilm { FilmFile file; FilmPicture picture; s32 shift; Film film; };
struct FileAlone { FilmFile file; s32 shift; Film film; };                // the two halves by themselves: only while a DrawnFilm is built or taken down
struct PictureAlone { FilmPicture picture; s32 shift; Film film; };
static_assert(sizeof(DrawnFilm) == 0x38); AT_OFFSET(DrawnFilm, picture, 4); AT_OFFSET(DrawnFilm, film, 0x10); AT_OFFSET(FileAlone, film, 8); AT_OFFSET(PictureAlone, film, 0xC);
// the number in front of the Film: how far it lies from where the class that is built just now would have it. 0 in a finished object
inline s32& shiftOf(void* film) { return reinterpret_cast<s32*>(film)[-1]; }

template <class Whole> Whole* wholeAt(void* film) { return reinterpret_cast<Whole*>(static_cast<u8*>(film) - offsetof(Whole, film)); }
inline FilmFile* fileAt(void* film) { return &wholeAt<FileAlone>(film)->file; }
inline FilmPicture* pictureAt(void* film) { return &wholeAt<PictureAlone>(film)->picture; }

// ---- the full-screen films: a page of the game with two film widgets and a black picture behind them
struct FilmPlayer : WatchingScreen {
    Ref<Widget> page, playing, wideFilm, film, black;                     // playing = the one of the two that shows a film now, null = none yet
    u8 maySkip, gap31[3];                                                 // the player may end the film; during a mission always
};
AT_OFFSET(FilmPlayer, page, 0x1C); AT_OFFSET(FilmPlayer, maySkip, 0x30);

// ---- the film a mission script asks for at the end of the mission
struct MissionFilm {
    u32 unknown00, unknown04;
    float depth;                                                          // of the film in the picture
    float unknown0C;                                                      // ? 1
    u8 unknown10, unknown11, gap12[2];
    String name;
    u32 unknown1C;
    u8 unknown20, endedByScript, gap22[2];                                // endedByScript: the script ended the mission with this film
};
AT_OFFSET(MissionFilm, name, 0x14); AT_OFFSET(MissionFilm, endedByScript, 0x21); static_assert(sizeof(MissionFilm) == 0x24);
}  // namespace menu::film
