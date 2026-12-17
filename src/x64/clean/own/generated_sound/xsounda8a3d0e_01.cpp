// xsounda8a3d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda8a3d0e_calls.h"
#include "../auto/plain_support.h"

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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_A8A700(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word18 = memory<u32>(entry - 0x18);
    u32 &word34 = memory<u32>(entry - 0x34), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::SpatialSoundChannel_Configure;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word5C = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 0x4C);
    enter(c, entry - 0x5C, game::exe::fn::sound::BSP_SoundSample_GetOptions, game::exe::fn::sound::SpatialSoundChannel_Configure + 0x23);  // SoundSample_GetOptions
    word60 = eax;
    ecx = entry - 0x54;
    enter(c, entry - 0x60, game::exe::fn::sound::BSP_SoundSampleOptions_CopyConstruct, game::exe::fn::sound::SpatialSoundChannel_Configure + 0x2D);  // SoundSampleOptions_CopyConstruct
    fpu.push(part<float>(word44, 0));
    eax = memory<u32>(esi + 0x54);
    part<float>(word60, 0) = float(fpu.pop());
    word4 = 0;
    fpu.push(part<float>(word48, 0));
    part<float>(word64, 0) = float(fpu.pop());
    word68 = eax;
    enter(c, entry - 0x68, game::exe::fn::other::fn_C2DF5C, game::exe::fn::sound::SpatialSoundChannel_Configure + 0x50);
    if (eax != 0x2Bu) goto atA8A765;
    ecx = memory<u32>(game::exe::var::mission::sounds);
    word60 = game::exe::var::text::Out_of_sounjd_memory;  // "Out of sounjd memory:"
    enter(c, entry - 0x60, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, game::exe::fn::sound::SpatialSoundChannel_Configure + 0x65);  // SoundSystem_SampleFmodMemoryStats
atA8A765:
    edx = memory<u32>(esi + 0x54);
    ecx = entry - 0x58;
    word60 = ecx;
    word64 = edx;
    enter(c, entry - 0x64, game::exe::fn::other::fn_C2DF56, game::exe::fn::sound::SpatialSoundChannel_Configure + 0x73);
    if (eax != 0x2Bu) goto atA8A788;
    ecx = memory<u32>(game::exe::var::mission::sounds);
    word60 = game::exe::var::text::Out_of_sounjd_memory;  // "Out of sounjd memory:"
    enter(c, entry - 0x60, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, game::exe::fn::sound::SpatialSoundChannel_Configure + 0x88);  // SoundSystem_SampleFmodMemoryStats
atA8A788:
    { const u8 left = part<u8>(word34, 0), right = 0, result = u8(left - right); zero = result == 0; }
    eax = word58;
    if (zero) goto atA8A79F;
    eax &= 0xFFEFFFFFu;
    eax |= 0x200000u;
    goto atA8A7A9;
atA8A79F:
    eax &= 0xFFDFFFFFu;
    eax |= 0x100000u;
atA8A7A9:
    if (part<u8>(word40, 0) == 0) goto atA8A7BC;
    eax &= 0xFFFFFDFFu;
    eax |= 0x100u;
    goto atA8A7C6;
atA8A7BC:
    eax &= 0xFFFFFEFFu;
    eax |= 0x200u;
atA8A7C6:
    word60 = eax;
    word58 = eax;
    eax = memory<u32>(esi + 0x54);
    word64 = eax;
    enter(c, entry - 0x64, game::exe::fn::other::fn_C2DF50, game::exe::fn::sound::SpatialSoundChannel_Configure + 0xD4);
    { const u32 left = eax, right = 0x2Bu, result = u32(left - right); zero = result == 0; }
    esi = word5C;
    if (!zero) goto atA8A7EA;
    ecx = memory<u32>(game::exe::var::mission::sounds);
    word5C = game::exe::var::text::Out_of_sounjd_memory;  // "Out of sounjd memory:"
    enter(c, entry - 0x5C, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, game::exe::fn::sound::SpatialSoundChannel_Configure + 0xEA);  // SoundSystem_SampleFmodMemoryStats
atA8A7EA:
    word5C = 0;
    ecx = entry - 0x18;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x5C, game::exe::fn::sound::BSP_SoundSampleParameters_Resize, game::exe::fn::sound::SpatialSoundChannel_Configure + 0xFD);  // SoundSampleParameters_Resize
    ecx = word18;
    word5C = ecx;
    enter(c, entry - 0x5C, game::exe::fn::crt::free, game::exe::fn::sound::SpatialSoundChannel_Configure + 0x107);  // _free_00bf6989
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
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
    {EXE_ROW(fn::sound::SpatialSoundChannel_Configure), "auto_sound", "SpatialSoundChannel_Configure", enter_A8A700},
    {EXE_ROW(fn::guiSound::defaultOrCopyFactory), "auto_sound", "GuiSound_DefaultOrCopyFactory", GAME_MEMBER(GuiSound_DefaultOrCopyFactory)},
    {EXE_ROW(fn::sound::GuiSound_GetOwnTypeId), "auto_sound", "GuiSound_GetOwnTypeId", GAME_STDCALL(GuiSound_GetOwnTypeId)},
    {EXE_ROW(fn::sound::GuiSound_GetTypeName), "auto_sound", "GuiSound_GetTypeName", GAME_STDCALL(GuiSound_GetTypeName)},
    {EXE_ROW(fn::sound::GuiSound_Update), "auto_sound", "GuiSound_Update", GAME_MEMBER(GuiSound_Update)},
};
const bool installed = install(rows);
}  // namespace
}
