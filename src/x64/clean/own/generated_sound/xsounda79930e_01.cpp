// xsounda79930e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda79930e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda79930e {
namespace {
// A79930
s32 SoundFile_FmodRead(Object_1* object, s32 arg2, u32 arg3, Ref<Object_1>* to, s32 arg5) {
    Object_2& local = argumentObject<Object_2>(1);
    const u32 value_8 = local.field_8;
    callVirtual(local.field_0.get(), 9, {local.field_4, value_8, &local});
    auto* child_C = local.field_C.get();
    auto* child_0 = local.field_0.get();
    if (child_C) (*child_C).address = addressOf(child_0);
    return addressOf(child_0) < value_8 ? 22 : 0;
}

// A79970
s32 SoundFile_FmodSeek(Object_3* object, s32 arg2, u32) {
    callVirtual(object, 7, {arg2, 0, 0});
    return 0;
}

// A79990
bool SoundChannel_DidVirtualStateChange(SoundChannel* self) {
    return self->wasSilent != self->silent;
}

// A799A0
u8 SoundChannel_SetPaused(SoundChannel* self, s32 arg1) {
    const s32 value = u8(arg1);
    self->paused = u8(value);
    return u8(value);
}

// A7A3F0
void SoundManager_DirtyClassEntries(SoundManager* self, u32 mask) {
    auto* child_8C = self->field_8C.get();
    auto* p = child_8C + self->field_90;
    for (; child_8C != p; ++child_8C) {
        auto* child_8C2 = (*child_8C).get();
        const s32 value = mask & (1u << s32(child_8C2->field_44->field_8 & 0x1Fu));
        if (value != 0) child_8C2->field_14 = 1;
    }
}

// A7A440
void SoundManager_ApplyGlobalLevel(SoundManager* self, float level) {
    self->field_4C = level;
    exe::SoundManager_DirtyClassEntries(self, 65535);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_SoundFile_FmodRead), "auto_sound", "SoundFile_FmodRead", GAME_STDCALL(SoundFile_FmodRead)},
    {EXE_ROW(fn::files::BSP_SoundFile_FmodSeek), "auto_sound", "SoundFile_FmodSeek", GAME_STDCALL(SoundFile_FmodSeek)},
    {EXE_ROW(fn::sound::SoundChannel_DidVirtualStateChange), "auto_sound", "SoundChannel_DidVirtualStateChange", GAME_MEMBER(SoundChannel_DidVirtualStateChange)},
    {EXE_ROW(fn::sound::SoundChannel_SetPaused), "auto_sound", "SoundChannel_SetPaused", GAME_MEMBER(SoundChannel_SetPaused)},
    {EXE_ROW(fn::sound::BSP_SoundManager_DirtyClassEntries), "auto_sound", "SoundManager_DirtyClassEntries", GAME_MEMBER(SoundManager_DirtyClassEntries)},
    {EXE_ROW(fn::mission::setLoudness), "auto_sound", "SoundManager_ApplyGlobalLevel", GAME_MEMBER(SoundManager_ApplyGlobalLevel)},
};
extern "C" const x32::Fn k3a_00A7A440 = GAME_MEMBER(SoundManager_ApplyGlobalLevel); extern "C" void k3_00A7A440(x32::Cpu& c) { k3a_00A7A440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A7A3F0 = GAME_MEMBER(SoundManager_DirtyClassEntries); extern "C" void k3_00A7A3F0(x32::Cpu& c) { k3a_00A7A3F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
