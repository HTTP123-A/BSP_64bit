// xsounda7d5c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7d5c0e {
#pragma pack(push, 1)
struct SoundEntryArray;
struct Object_2;
struct SoundGroupEffectPointers;
struct SoundConfiguredGroup;

struct SoundEntryArray {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundEntryArray) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct SoundGroupEffectPointers {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundGroupEffectPointers) == 0xC);
struct SoundConfiguredGroup {
    s32 name;
    s32 field_4;
    s32 field_8;
    SoundGroupEffectPointers field_C;
};
static_assert(sizeof(SoundConfiguredGroup) == 0x18);
#pragma pack(pop)
}
