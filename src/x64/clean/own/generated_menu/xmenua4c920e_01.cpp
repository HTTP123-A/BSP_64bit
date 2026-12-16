// xmenua4c920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenua4c920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenua4c920e {
namespace {
// A4C920
// to polish: 8 places without a name
void MovieFileBase_Destruct(MovieFileBase* self) {
    at<s32>(self, at<s32>(pointer<u8>(at<s32>(self, -8)), 4) + -8) = kTable_MovieFileBase;
    const s32 value = at<s32>(pointer<u8>(at<s32>(self, -8)), 4);
    at<s32>(self, value + -12) = value - 8;
}

// A4C980
// to polish: 9 places without a name
Object_3* MovieDecoder_ApplyVolume(MovieDecoder* self, float x1) {
    const float x = !(0.0f > x1) ? (x1 > 1.0f ? 1.0f : x1) : 0.0f;
    const s32 value = at<s32>(self, at<s32>(pointer<u8>(at<s32>(self, -8)), 4) + -4);
    call(imported(kImport_BinkSetVolume_12), 0, {value, 0, s32(x * 0.70710677f * 32768.0f)});
    Object_3* object = pointer<Object_3>(at<s32>(self, -8));
    at<float>(self, object->field_4 + 4) = x1;
    return object;
}

// A4C9F0
// to polish: 2 places without a name
Object_3* MovieDecoder_ApplyVolume_VtordispThunk2(MovieFileBase* self, s32 arg1) {
    return exe::MovieDecoder_ApplyVolume(s32(addressOf(self)) - at<s32>(self, -4), arg1);
}

// A4CA00
// to polish: 7 places without a name
Object_4* MovieFileBase_ScalarDelete(MovieFileBase* self, u32 arg1) {
    auto* object = as<Object_4>(advance(self, -8));
    auto* movieDecoder = &object->field_8;
    at<s32>(movieDecoder, object->field_0->field_4 + -8) = kTable_MovieFileBase;
    const s32 value = at<s32>(pointer<u8>(at<s32>(movieDecoder, -8)), 4);
    at<s32>(movieDecoder, value + -12) = value - 8;
    exe::MovieDecoder_DestructState(movieDecoder);
    if (arg1 & 1) exe::free(object);
    return object;
}

// A4CA40
// to polish: 9 places without a name
u8 MovieDecoder_Open(MovieDecoder* self, String* string, s32 arg2, s32 arg3) {
    Object_7& local = argumentObject<Object_7>(1);
    auto* child_0 = local.field_0.get();
    exe::MovieDecoder_BeginOpen(advance(self, at<s32>(pointer<u8>(at<s32>(self, -8)), 4) + -8), child_0, 1, 0);
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    string2.assign(*child_0);
    exe::VFS_ProbeAndReplaceFileName(g_109CEEC, &string2);
    local.field_0.address = 0;
    call(imported(kImport_BinkSetSoundTrack_8), 0, {1, &local});
    auto* characters = string2.characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::data_F8AF00);
    const s32 result = call<s32>(imported(kImport_BinkOpen_8), 0, {characters, 16384});
    at<s32>(self, at<s32>(pointer<u8>(at<s32>(self, -8)), 4) + -4) = result;
    auto* characters2 = string2.characters.get();
    const bool yes = at<s32>(self, at<s32>(pointer<u8>(at<s32>(self, -8)), 4) + -4) != 0;
    if (characters2) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters2);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value, 1);
    }
    return yes;
}

// A4CB40
// to polish: 2 places without a name
bool MovieDecoder_Open_VtordispThunk2(MovieFileBase* self, String* string, s32 arg2, s32 arg3) {
    return exe::MovieDecoder_Open(s32(addressOf(self)) - at<s32>(self, -4), string, arg2, arg3);
}

// A4CB60
s32 MovieDecoder_Pause(MovieDecoder* self, s32 arg1) {
    const s32 movie = self->movie;
    if (movie == 0) return movie;
    const s32 value = u8(arg1);
    if (u8(value) == 0) self->volumeDelay = 0.5f;
    const s32 result = call<s32>(imported(kImport_BinkPause_8), 0, {movie, u8(value)});
    return result;
}

// A4CB90
void MovieDecoder_SetRunning(MovieDecoder* self, s32 arg1) {
    const s32 value = u8(arg1);
    if (u8(value) != 0 && self->playing == 0) {
        callVirtual(self, 6 /* Seek */, {0});
        self->clock = 0.0f;
    }
    self->playing = u8(value);
}

// A4CBD0
void MovieDecoder_SetVolumeImmediate(MovieDecoder* self, float x1) {
    self->volume = x1;
    self->wantedVolume = x1;
    callVirtual(self, 1 /* VtordispThunk */, {x1});
}

// A4CC70
void MovieDecoder_Seek(MovieDecoder* self, s32 arg1) {
    const s32 movie = self->movie;
    self->finished = 0;
    if (movie == 0) return;
    call(imported(kImport_BinkGoto_12), 0, {movie, arg1, 0});
    exe::MovieDecoder_EnsureFrameSeconds(self);
    const float frameSeconds = self->frameSeconds;
    float x = float(arg1);
    if (arg1 < 0) x += 4.2949673e+09f;
    self->clock = frameSeconds * x;
}

// A4CCC0
s32 MovieDecoderBase_SetAllTrackVolumes(MovieDecoder* self, float x1) {
    if (0.0f > x1) {
        x1 = 0.0f;
    }
    else if (x1 > 1.0f) x1 = 1.0f;
    const s32 value = s32(x1 * 32768.0f);
    const s32 global_CE23C8 = g_CE23C8;
    call(u32(global_CE23C8), 0, {self->movie, 0, value});
    call(u32(global_CE23C8), 0, {self->movie, 1, value});
    call(u32(global_CE23C8), 0, {self->movie, 2, value});
    return call<s32>(u32(global_CE23C8), 0, {self->movie, 3, value});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MovieFileBase_Destruct), "auto_menu", "MovieFileBase_Destruct", GAME_MEMBER(MovieFileBase_Destruct)},
    {EXE_ROW(fn::other::BSP_MovieDecoder_ApplyVolume), "auto_menu", "MovieDecoder_ApplyVolume", GAME_MEMBER(MovieDecoder_ApplyVolume)},
    {EXE_ROW(fn::menu::MovieDecoder_ApplyVolume_VtordispThunk2), "auto_menu", "MovieDecoder_ApplyVolume_VtordispThunk2", GAME_MEMBER(MovieDecoder_ApplyVolume_VtordispThunk2)},
    {EXE_ROW(fn::other::BSP_MovieFileBase_ScalarDelete), "auto_menu", "MovieFileBase_ScalarDelete", GAME_MEMBER(MovieFileBase_ScalarDelete)},
    {EXE_ROW(fn::other::BSP_MovieDecoder_Open), "auto_menu", "MovieDecoder_Open", GAME_MEMBER(MovieDecoder_Open)},
    {EXE_ROW(fn::menu::MovieDecoder_Open_VtordispThunk2), "auto_menu", "MovieDecoder_Open_VtordispThunk2", GAME_MEMBER(MovieDecoder_Open_VtordispThunk2)},
    {EXE_ROW(fn::menu::MovieDecoder_Pause), "auto_menu", "MovieDecoder_Pause", GAME_MEMBER(MovieDecoder_Pause)},
    {EXE_ROW(fn::menu::MovieDecoder_SetRunning), "auto_menu", "MovieDecoder_SetRunning", GAME_MEMBER(MovieDecoder_SetRunning)},
    {EXE_ROW(fn::other::BSP_MovieDecoder_SetVolumeImmediate), "auto_menu", "MovieDecoder_SetVolumeImmediate", GAME_MEMBER(MovieDecoder_SetVolumeImmediate)},
    {EXE_ROW(fn::menu::MovieDecoder_Seek), "auto_menu", "MovieDecoder_Seek", GAME_MEMBER(MovieDecoder_Seek)},
    {EXE_ROW(fn::menu::MovieDecoderBase_SetAllTrackVolumes), "auto_menu", "MovieDecoderBase_SetAllTrackVolumes", GAME_MEMBER(MovieDecoderBase_SetAllTrackVolumes)},
};
extern "C" const x32::Fn k3a_00A4C980 = GAME_MEMBER(MovieDecoder_ApplyVolume); extern "C" void k3_00A4C980(x32::Cpu& c) { k3a_00A4C980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4CA00 = GAME_MEMBER(MovieFileBase_ScalarDelete); extern "C" void k3_00A4CA00(x32::Cpu& c) { k3a_00A4CA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4CA40 = GAME_MEMBER(MovieDecoder_Open); extern "C" void k3_00A4CA40(x32::Cpu& c) { k3a_00A4CA40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4CBD0 = GAME_MEMBER(MovieDecoder_SetVolumeImmediate); extern "C" void k3_00A4CBD0(x32::Cpu& c) { k3a_00A4CBD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4C920 = GAME_MEMBER(MovieFileBase_Destruct); extern "C" void k3_00A4C920(x32::Cpu& c) { k3a_00A4C920(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
