// xsounda8a3d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda8a3d0e_calls.h"

namespace game::xsounda8a3d0e {
namespace {
// A8A3D0
void SpatialSoundChannel_Destruct(SpatialSoundChannel* self) {
    self->vtable = kTable_SpatialSoundChannel;
    const s32 value_80 = self->field_80;
    if (value_80 != 0) {
        exe::function_C2DE30(value_80);
        if (exe::function_C2DE2A(self->field_80) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
        self->field_80 = 0;
    }
    exe::function_C2DE0C(self->handle);
    exe::SoundChannel_Destruct(self);
}

// A8A700
void SpatialSoundChannel_Configure(SpatialSoundChannel* self) {
    struct { Object_2 part; u8 rest[8]; } local_{};
    Object_2& local = local_.part;
    exe::SoundSampleOptions_CopyConstruct(&local.field_4, exe::SoundSample_GetOptions(self->sample));
    if (exe::function_C2DF5C(self->handle, local.field_10, local.field_14) == 43) {
        exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    }
    if (exe::function_C2DF56(self->handle, &local) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    const u32 value_0 = local.field_0;
    const u32 value = local.field_24 == 0 ? (value_0 & 0xFFDFFFFFu) | 0x100000u : (value_0 & 0xFFEFFFFFu) | 0x200000u;
    const u32 value2 = local.field_18 == 0 ? (value & 0xFFFFFEFFu) | 0x200u : (value & 0xFFFFFDFFu) | 0x100u;
    local.field_0 = value2;
    if (exe::function_C2DF50(self->handle, value2) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    exe::SoundSampleParameters_Resize(&local.field_40, 0);
    exe::free(local.field_40.field_0);
}

// AA1890
s32 GuiSound_DefaultOrCopyFactory(GuiSound* self) {
    auto* allocatePoolBlock = exe::GuiSound_AllocatePoolBlock();
    if (!self) {
        if (allocatePoolBlock) return exe::GuiSound_ConstructDefault(allocatePoolBlock);
    }
    else if (allocatePoolBlock) return exe::GuiSound_CopyConstruct(allocatePoolBlock, self);
    return 0;
}

// ACD0D0
s32 GuiSound_GetOwnTypeId() {
    return g_F8C124;
}

// ACD0E0
s32 GuiSound_GetTypeName() {
    return g_F8C130;
}

// ACD2C0
u32 GuiSound_Update(GuiSound* self, u32) {
    auto* child_F0 = self->field_F0.get();
    const u32 value = child_F0 ? -1 : 0;
    if (!(value & 0xE19311u)) return value;
    const u32 result = callVirtual<u32>(child_F0, 3);
    if (u8(result) == 0) return result;
    const u32 result2 = callVirtual<u32>(self, 13 /* SetVisible */, {0});
    return result2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SpatialSoundChannel_Destruct), "auto_sound", "SpatialSoundChannel_Destruct", GAME_MEMBER(SpatialSoundChannel_Destruct)},
    {EXE_ROW(fn::sound::SpatialSoundChannel_Configure), "auto_sound", "SpatialSoundChannel_Configure", GAME_MEMBER(SpatialSoundChannel_Configure)},
    {EXE_ROW(fn::guiSound::defaultOrCopyFactory), "auto_sound", "GuiSound_DefaultOrCopyFactory", GAME_MEMBER(GuiSound_DefaultOrCopyFactory)},
    {EXE_ROW(fn::sound::GuiSound_GetOwnTypeId), "auto_sound", "GuiSound_GetOwnTypeId", GAME_STDCALL(GuiSound_GetOwnTypeId)},
    {EXE_ROW(fn::sound::GuiSound_GetTypeName), "auto_sound", "GuiSound_GetTypeName", GAME_STDCALL(GuiSound_GetTypeName)},
    {EXE_ROW(fn::sound::GuiSound_Update), "auto_sound", "GuiSound_Update", GAME_MEMBER(GuiSound_Update)},
};
const bool installed = install(rows);
}  // namespace
}
