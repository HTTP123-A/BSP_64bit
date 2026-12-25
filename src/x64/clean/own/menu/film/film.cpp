// film.cpp - a film that plays: open, run, seek, volume, decode a picture into a texture. How the object is built up: film.h.
// The screen asks update() (A4CD70, gui_cpp) once per frame; that calls decode() when the Bink library says the next picture is due.
#include "film.h"
#include "own/runtime_library/library.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/shared/strings.h"
#include "own/shared/working_precision.h"

namespace menu::film {
namespace {
constexpr char kModule[] = "menu_film";
using runtime_library::system;
namespace library = exe::var::import;                                     // the places of the functions of binkw32.dll
namespace tables = exe::var::rdata;
constexpr u32 kTableFilm = tables::movieDecoderVtable, kTableDrawnFilm = tables::rdata_D24D98, kTableFilmFile = tables::rdata_D24DF0, kTableFilmPicture = tables::rdata_D24ED8;
constexpr u32 kPlacesInDrawn[] = {tables::rdata_D24DE8, tables::rdata_D24DE0}, kPlacesFileAlone = tables::rdata_D24E38, kPlacesPictureAlone = tables::rdata_D24F20;

constexpr u32 kPlainTrack = 0;                                            // sound track of the language-free sound; the other three are for 5.1 speakers ?
constexpr s32 kTracks = 4;
constexpr float kFullVolume = 32768.0f;                                   // of the Bink library
constexpr float kFilmShare = 0.70710677f;                                 // a film is played at this share of the volume (-3 dB)
constexpr u32 kChooseTrackFlag = 0x4000;                                     // BINKSNDTRACK: open with the tracks named before
constexpr u32 kSurface32 = 3;                                             // BINKSURFACE32: 4 bytes per pixel
constexpr s32 kFormatX8R8G8B8 = 22, kDynamicTexture = 1;                  // ? kDynamicTexture: the last word of the renderer's call
constexpr s32 kCreateTexture = 34;                                        // place in the renderer's class table

// ---- the part all films share
Film* constructFilm(Film* film) {
    *film = {};
    film->table = kTableFilm;
    film->volume = 1.0f;
    return film;
}
void logName(const Film* film, u32 format) { call(exe::fn::planes::complain, 0, {format, film->name.characters ? film->name.characters.address : exe::var::data::emptyPlayerName}); }

u8 isOver(const Film* film) { return film->isOver; }
void setOver(Film* film, u8 over) { film->isOver = over; }
void setRepeats(Film* film, u8 repeats) { film->repeats = repeats; }
void nothing() {}
void nothing1(u32) {}                                                     // the same with a word on the stack
u32 noTexture() { return 0; }                                             // a film without a picture part has no texture
u32 noTexture1(u32) { return 0; }
bool never() { return false; }                                            // ? a question of the class table that every film denies

// how long one picture stays: the library knows it once the film is open
void askSecondsPerFrame(Film* film) {
    if (film->secondsPerFrame != 0) return;
    const WorkingPrecision kept;
    alignas(16) BinkClock clock;
    system(library::binkw32_BinkGetRealtime_12, {film->bink.address, &clock, 1});
    film->secondsPerFrame = static_cast<float>(kept(1.0 / clock.framesPerSecond) * clock.secondsDivisor);
}
void seek(Film* film, u32 frame) {
    film->isOver = 0;
    if (!film->bink) return;
    system(library::binkw32_BinkGoto_12, {film->bink.address, frame, 0});
    askSecondsPerFrame(film);
    film->clock = static_cast<float>(static_cast<double>(film->secondsPerFrame) * frame);
}
void run(Film* film, u8 on) {
    if (on && !film->isRunning) {
        callVirtual(film, kSeek, {0});
        film->clock = 0;
    }
    film->isRunning = on;
}
void pause(Film* film, u8 on) {
    constexpr float kQuietAfterPause = 0.5f;                              // the volume starts to move this much later
    if (!film->bink) return;
    if (!on) film->volumeDelay = kQuietAfterPause;
    system(library::binkw32_BinkPause_8, {film->bink.address, on});
}
void close(Film* film) {
    logName(film, exe::var::text::Closing_movie_s);
    film->isOver = 1;
    if (!film->bink) return;
    system(library::binkw32_BinkClose_4, {film->bink.address});
    film->bink.address = 0;
}

// ---- volume, 0 to 1. The numbers outside are taken for the nearest one, not a number stays what it is
float limited(float volume) { return volume < 0 ? 0.0f : volume > 1.0f ? 1.0f : volume; }
void setTrackVolume(const Film* film, u32 track, double volume) { system(library::binkw32_BinkSetVolume_12, {film->bink.address, track, static_cast<s32>(volume)}); }

void setVolumeAtOnce(Film* film, float volume) {
    film->volume = film->wantedVolume = volume;
    callVirtual(film, kSetLoudness, {volume});
}
void setLoudnessOfAllTracks(const Film* film, float volume) {             // of the shared part alone; a DrawnFilm has setLoudness below
    for (u32 track = 0; track < kTracks; ++track) setTrackVolume(film, track, static_cast<double>(limited(volume)) * kFullVolume);
}
void setLoudness(void* at, float volume) {
    Film* film = filmOf(fileAt(at));
    const WorkingPrecision kept;
    setTrackVolume(film, kPlainTrack, kept(static_cast<double>(limited(volume)) * kFilmShare) * kFullVolume);
    film->volume = volume;
}

// ---- the half that opens the file
// The class table a film shows changes while it is built and taken down: that of the half that is at work. The shift in front of the Film goes with it
template <class Whole, class Half> void showClass(Half* half, u32 table) {
    Film* film = filmOf(half);
    film->table = table;
    shiftOf(film) = half->places->film - static_cast<s32>(offsetof(Whole, film));
}
FilmFile* constructFile(FilmFile* file, s32 isAlone) {                    // isAlone 0 = half of a DrawnFilm, which has made the Film itself
    if (isAlone) {
        file->places.address = kPlacesFileAlone;
        constructFilm(&reinterpret_cast<FileAlone*>(file)->film);
    }
    showClass<FileAlone>(file, kTableFilmFile);
    return file;
}
void destructFile(void* at) { showClass<FileAlone>(fileAt(at), kTableFilmFile); }
FileAlone* deleteFile(void* at, u8 freeToo) {
    auto* whole = wholeAt<FileAlone>(at);
    destructFile(at);
    call(exe::fn::other::BSP_MovieDecoder_DestructState, at);
    if (freeToo & 1) release(whole);
    return whole;
}
bool open(void* at, const String* name, u32, u32) {
    Film* film = filmOf(fileAt(at));
    call(exe::fn::other::BSP_MovieDecoder_BeginOpen, film, {name, 1, 0}); // closes the film that was open, notes the name
    OwnedString path;
    path.assign(*name);
    call(exe::fn::files::BSP_VFS_ProbeAndReplaceFileName, owners::fileSystem<Ref<void>>().get(), {&path});                 // a mod or the language may have its own file
    const u32 track = kPlainTrack;
    system(library::binkw32_BinkSetSoundTrack_8, {1, &track});
    film->bink.address = system(library::binkw32_BinkOpen_8, {path.characters ? path.characters.address : exe::var::data::data_F8AF00, kChooseTrackFlag});
    return static_cast<bool>(film->bink);
}

// ---- the half that shows the pictures
FilmPicture* constructPicture(FilmPicture* picture, s32 isAlone) {
    if (isAlone) {
        picture->places.address = kPlacesPictureAlone;
        constructFilm(&reinterpret_cast<PictureAlone*>(picture)->film);
    }
    showClass<PictureAlone>(picture, kTableFilmPicture);
    picture->texture.address = 0;
    return picture;
}
void letGo(Ref<Texture>& texture) { static_cast<Counted<Texture>&>(texture).set(nullptr); }
void destructPicture(void* at) {
    showClass<PictureAlone>(pictureAt(at), kTableFilmPicture);
    letGo(pictureAt(at)->texture);
}
PictureAlone* deletePicture(void* at, u8 freeToo) {
    auto* whole = wholeAt<PictureAlone>(at);
    destructPicture(at);
    call(exe::fn::other::BSP_MovieDecoder_DestructState, at);
    if (freeToo & 1) release(whole);
    return whole;
}
u32 textureOf(void* at, u32) { return pictureAt(at)->texture.address; }
void setTexture(void* at, u32 texture) { pictureAt(at)->texture.address = texture; }                       // takes the caller's use of it over
u32 makeTexture(void* at) {
    FilmPicture* picture = pictureAt(at);
    letGo(picture->texture);
    const BinkFilm* bink = filmOf(picture)->bink.get();
    if (!bink) return 0;
    picture->texture.address = callVirtual<u32>(owners::renderer<Ref<void>>().get(), kCreateTexture, {bink->width, bink->height, 1, kFormatX8R8G8B8, kDynamicTexture});
    return picture->texture.address;
}
void decode(void* at) {
    FilmPicture* picture = pictureAt(at);
    const Film* film = filmOf(picture);
    system(library::binkw32_BinkDoFrame_4, {film->bink.address});
    if (Texture* texture = picture->texture.get()) {
        Locked locked{};
        Ref<Surface> surface{callVirtual<u32>(texture, kTopSurface, {0, 0})};
        callVirtual(surface.get(), kLock, {&locked, 0, 0});
        system(library::binkw32_BinkCopyToBuffer_28, {film->bink.address, locked.pixels, locked.bytesPerRow, film->bink->height, 0, 0, kSurface32});
        callVirtual(picture->texture.get(), kUnlock, {0});
        static_cast<Counted<Surface>&>(surface).set(nullptr);
    }
    if (film->bink->frame != film->bink->frameCount) system(library::binkw32_BinkNextFrame_4, {film->bink.address});                             // the last picture stays
}

// ---- both halves
DrawnFilm* constructDrawn(DrawnFilm* whole, s32 makesFilm) {
    if (makesFilm) {
        whole->file.places.address = kPlacesInDrawn[0];
        whole->picture.places.address = kPlacesInDrawn[1];
        constructFilm(&whole->film);
    }
    constructFile(&whole->file, 0);
    constructPicture(&whole->picture, 0);
    showClass<DrawnFilm>(&whole->file, kTableDrawnFilm);
    return whole;
}
void destructDrawn(void* at) {                                            // the halves; the Film goes afterwards (A4C880)
    auto* whole = wholeAt<DrawnFilm>(at);
    showClass<DrawnFilm>(&whole->file, kTableDrawnFilm);
    destructPicture(&reinterpret_cast<PictureAlone*>(&whole->picture)->film);
    destructFile(&reinterpret_cast<FileAlone*>(&whole->file)->film);
}
Film* newFilm(u32) {                                                      // what a film widget asks its factory for
    return &constructDrawn(static_cast<DrawnFilm*>(allocate(sizeof(DrawnFilm))), 1)->film;
}

// ---- the entries of the class tables: called with the address of the Film, they take off the shift and go on
template <auto F, u32 BACK = 0> struct Shifted;
template <class R, class... P, R (*F)(void*, P...), u32 BACK> struct Shifted<F, BACK> {
    static R run(void* film, P... p) { return F(static_cast<u8*>(film) - shiftOf(film) - BACK, p...); }
};
constexpr u32 kFileBack = offsetof(DrawnFilm, film) - offsetof(FileAlone, film);                         // the file half of a DrawnFilm lies this much further in front of the Film
void setLoudnessOfDrawn(void* film, float volume) { Shifted<&setLoudness, kFileBack>::run(film, volume); }
DrawnFilm* deleteDrawn(void* at, u8 freeToo) { return call<DrawnFilm*>(exe::fn::other::BSP_MovieDecoder_ScalarDelete, at, {freeToo}); }
bool neverAt(void*) { return never(); }

x32::Rep rows[] = {
    MENU_ROW(exe::fn::other::BSP_MovieDecoder_ConstructState, constructFilm),
    MENU_ROW(exe::fn::network::MovieDecoder_Completed, isOver),
    MENU_ROW(exe::fn::network::MovieDecoder_MarkCompleted, setOver),
    MENU_ROW(exe::fn::menu::MovieDecoder_SetLoop, setRepeats),
    MENU_STDCALL(exe::fn::network::MovieDecoder_Nop_Ret4, nothing1),
    MENU_STDCALL(exe::fn::network::MovieDecoder_Nop, nothing),
    MENU_STDCALL(exe::fn::network::MovieFileBase_Nop_Ret4, nothing1),
    MENU_STDCALL(exe::fn::network::MovieFileBase_ReturnZero, noTexture),
    MENU_STDCALL(exe::fn::network::MovieFileBase_ReturnZero_Ret4, noTexture1),
    MENU_STDCALL(exe::fn::other::BSP_MovieDecoder_ReturnFalse, never),
    MENU_ROW(exe::fn::app::BSP_MovieDecoder_EnsureFrameSeconds, askSecondsPerFrame),
    MENU_ROW(exe::fn::menu::MovieDecoder_Seek, seek),
    MENU_ROW(exe::fn::menu::MovieDecoder_SetRunning, run),
    MENU_ROW(exe::fn::menu::MovieDecoder_Pause, pause),
    MENU_ROW(exe::fn::menu::MovieDecoder_Close, close),
    MENU_ROW(exe::fn::other::BSP_MovieDecoder_SetVolumeImmediate, setVolumeAtOnce),
    MENU_ROW(exe::fn::menu::MovieDecoderBase_SetAllTrackVolumes, setLoudnessOfAllTracks),
    MENU_ROW(exe::fn::other::BSP_MovieDecoder_ApplyVolume, setLoudness),
    MENU_ROW(exe::fn::other::BSP_MovieFileBase_Construct, constructFile),
    MENU_ROW(exe::fn::other::BSP_MovieFileBase_Destruct, destructFile),
    MENU_ROW(exe::fn::other::BSP_MovieFileBase_ScalarDelete, deleteFile),
    MENU_ROW(exe::fn::other::BSP_MovieDecoder_Open, open),
    MENU_ROW(exe::fn::render::BSP_MovieTextureBase_Construct, constructPicture),
    MENU_ROW(exe::fn::render::BSP_MovieTextureBase_Destruct, destructPicture),
    MENU_ROW(exe::fn::render::BSP_MovieTextureBase_ScalarDelete, deletePicture),
    MENU_ROW(exe::fn::other::BSP_MovieDecoder_GetFieldMinus8, textureOf),
    MENU_ROW(exe::fn::other::BSP_MovieDecoder_SetFieldMinus8, setTexture),
    MENU_ROW(exe::fn::app::BSP_MovieDecoder_PrepareFrame, makeTexture),
    MENU_ROW(exe::fn::app::BSP_MovieDecoder_DecodeFrame, decode),
    MENU_ROW(exe::fn::other::BSP_MovieDecoder_Construct, constructDrawn),
    MENU_ROW(exe::fn::menu::MovieDecoder_DestructBases, destructDrawn),
    MENU_STDCALL(exe::fn::menu::MovieFactory_CreateDecoder, newFilm),
    {EXE_ROW(fn::menu::MovieDecoder_ApplyVolume_VtordispThunk), kModule, "setLoudness of a DrawnFilm", GAME_MEMBER(setLoudnessOfDrawn)},
    {EXE_ROW(fn::menu::MovieDecoder_ApplyVolume_VtordispThunk2), kModule, "setLoudness of a FileAlone", GAME_MEMBER(Shifted<&setLoudness>::run)},
    {EXE_ROW(fn::menu::MovieDecoder_Open_VtordispThunk2), kModule, "open of a FileAlone", GAME_MEMBER(Shifted<&open>::run)},
    {EXE_ROW(fn::menu::MovieFileBase_ScalarDelete_VtordispThunk), kModule, "deleteFile of a FileAlone", GAME_MEMBER(Shifted<&deleteFile>::run)},
    {EXE_ROW(fn::menu::MovieTextureBase_ScalarDelete_VtordispThunk), kModule, "deletePicture of a PictureAlone", GAME_MEMBER(Shifted<&deletePicture>::run)},
    {EXE_ROW(fn::menu::MovieDecoder_ScalarDelete_VtordispThunk), kModule, "deleteDrawn of a DrawnFilm", GAME_MEMBER(Shifted<&deleteDrawn>::run)},
    {EXE_ROW(fn::menu::MovieDecoder_DecodeFrame_VtordispThunk), kModule, "decode of a film", GAME_MEMBER(Shifted<&decode>::run)},
    {EXE_ROW(fn::menu::MovieDecoder_PrepareFrame_VtordispThunk), kModule, "makeTexture of a film", GAME_MEMBER(Shifted<&makeTexture>::run)},
    {EXE_ROW(fn::menu::MovieDecoder_SetFieldMinus8_VtordispThunk), kModule, "setTexture of a film", GAME_MEMBER(Shifted<&setTexture>::run)},
    {EXE_ROW(fn::menu::MovieDecoder_GetFieldMinus8_VtordispThunk), kModule, "textureOf of a film", GAME_MEMBER(Shifted<&textureOf>::run)},
    {EXE_ROW(fn::menu::MovieDecoder_ReturnFalse_VtordispThunk), kModule, "never of a film", GAME_MEMBER(Shifted<&neverAt>::run)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu::film
extern "C" const x32::Fn k3a_00A4CEE0 = game::entryOf<x32::CC_THISCALL, &::menu::film::constructFilm>(); extern "C" void k3_00A4CEE0(x32::Cpu& c) { k3a_00A4CEE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4C760 = game::entryOf<x32::CC_STDCALL, &::menu::film::never>(); extern "C" void k3_00A4C760(x32::Cpu& c) { k3a_00A4C760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4CC10 = game::entryOf<x32::CC_THISCALL, &::menu::film::askSecondsPerFrame>(); extern "C" void k3_00A4CC10(x32::Cpu& c) { k3a_00A4CC10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4CBD0 = game::entryOf<x32::CC_THISCALL, &::menu::film::setVolumeAtOnce>(); extern "C" void k3_00A4CBD0(x32::Cpu& c) { k3a_00A4CBD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4C980 = game::entryOf<x32::CC_THISCALL, &::menu::film::setLoudness>(); extern "C" void k3_00A4C980(x32::Cpu& c) { k3a_00A4C980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4C8B0 = game::entryOf<x32::CC_THISCALL, &::menu::film::constructFile>(); extern "C" void k3_00A4C8B0(x32::Cpu& c) { k3a_00A4C8B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4C920 = game::entryOf<x32::CC_THISCALL, &::menu::film::destructFile>(); extern "C" void k3_00A4C920(x32::Cpu& c) { k3a_00A4C920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4CA00 = game::entryOf<x32::CC_THISCALL, &::menu::film::deleteFile>(); extern "C" void k3_00A4CA00(x32::Cpu& c) { k3a_00A4CA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4CA40 = game::entryOf<x32::CC_THISCALL, &::menu::film::open>(); extern "C" void k3_00A4CA40(x32::Cpu& c) { k3a_00A4CA40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4D040 = game::entryOf<x32::CC_THISCALL, &::menu::film::constructPicture>(); extern "C" void k3_00A4D040(x32::Cpu& c) { k3a_00A4D040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4D0F0 = game::entryOf<x32::CC_THISCALL, &::menu::film::destructPicture>(); extern "C" void k3_00A4D0F0(x32::Cpu& c) { k3a_00A4D0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4C750 = game::entryOf<x32::CC_THISCALL, &::menu::film::textureOf>(); extern "C" void k3_00A4C750(x32::Cpu& c) { k3a_00A4C750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4D090 = game::entryOf<x32::CC_THISCALL, &::menu::film::setTexture>(); extern "C" void k3_00A4D090(x32::Cpu& c) { k3a_00A4D090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4D140 = game::entryOf<x32::CC_THISCALL, &::menu::film::makeTexture>(); extern "C" void k3_00A4D140(x32::Cpu& c) { k3a_00A4D140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4D1B0 = game::entryOf<x32::CC_THISCALL, &::menu::film::decode>(); extern "C" void k3_00A4D1B0(x32::Cpu& c) { k3a_00A4D1B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4D2F0 = game::entryOf<x32::CC_THISCALL, &::menu::film::deletePicture>(); extern "C" void k3_00A4D2F0(x32::Cpu& c) { k3a_00A4D2F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4C660 = game::entryOf<x32::CC_THISCALL, &::menu::film::constructDrawn>(); extern "C" void k3_00A4C660(x32::Cpu& c) { k3a_00A4C660(c); }   // K3 direct target
