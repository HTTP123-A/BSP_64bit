// xsounda7f050e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7f050e {
#pragma pack(push, 1)
struct SoundListenerTable;
struct Object_2;
struct SoundClassArray;
struct SoundConfiguredGroups;
struct SoundConfiguredGroup;

struct SoundListenerTable {
    s32 data;
    s32 count;
    s32 strings;
};
static_assert(sizeof(SoundListenerTable) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct SoundClassArray {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(SoundClassArray) == 0x8);
struct SoundConfiguredGroups {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundConfiguredGroups) == 0xC);
struct SoundConfiguredGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundConfiguredGroup) == 0x4);
#pragma pack(pop)
}
