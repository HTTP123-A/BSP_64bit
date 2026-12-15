// xsounda7f560e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7f560e {
#pragma pack(push, 1)
struct SoundConfigurationEffects;
struct SoundConfiguredGroup;
struct SoundClassTable;
struct SoundSystem;
struct SoundSample;
struct SoundInstance;

struct SoundConfigurationEffects {
    u8 unknown_0[0x128];
    s32 field_128;
    s32 field_12C;
    u8 unknown_130[0x14];
    s32 field_144;
    s32 field_148;
    s32 field_14C;
    s32 field_150;
    s32 field_154;
};
static_assert(sizeof(SoundConfigurationEffects) == 0x158);
struct SoundConfiguredGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundConfiguredGroup) == 0x4);
struct SoundClassTable {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(SoundClassTable) == 0x8);
struct SoundSystem {
    u8 unknown_0[0x98];
    SoundClassTable classes;
    u8 unknown_A0[0xC0];
    s32 field_160;
};
static_assert(sizeof(SoundSystem) == 0x164);
struct SoundSample {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSample) == 0x4);
struct SoundInstance {
    s32 vtable;
    u8 unknown_4[0x50];
    s32 handle;
    u8 field_58;
    u8 field_59;
    u8 field_5A;
    u8 unknown_5B[0x1];
};
static_assert(sizeof(SoundInstance) == 0x5C);
#pragma pack(pop)
}
