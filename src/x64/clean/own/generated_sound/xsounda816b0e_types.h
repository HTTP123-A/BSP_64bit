// xsounda816b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda816b0e {
#pragma pack(push, 1)
struct SoundConfiguredTypes;
struct SoundEntryArray;
struct SoundClassTable;
struct SoundListenerOwner;
struct SoundConfiguredGroups;
struct SoundSystemDsps;
struct SoundSystem;

struct SoundConfiguredTypes {
    s32 field_0;
};
static_assert(sizeof(SoundConfiguredTypes) == 0x4);
struct SoundEntryArray {
    s32 field_0;
};
static_assert(sizeof(SoundEntryArray) == 0x4);
struct SoundClassTable {
    s32 field_0;
};
static_assert(sizeof(SoundClassTable) == 0x4);
struct SoundListenerOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundListenerOwner) == 0x4);
struct SoundConfiguredGroups {
    s32 field_0;
};
static_assert(sizeof(SoundConfiguredGroups) == 0x4);
struct SoundSystemDsps {
    s32 field_0;
};
static_assert(sizeof(SoundSystemDsps) == 0x4);
struct SoundSystem {
    s32 vtable;
    u8 unknown_4[0x34];
    SoundConfiguredTypes types;
    u8 unknown_3C[0x38];
    u32 field_74;
    u8 unknown_78[0x8];
    u32 field_80;
    u8 unknown_84[0x8];
    SoundEntryArray field_8C;
    u8 unknown_90[0x8];
    SoundClassTable classes;
    u8 unknown_9C[0x8];
    SoundListenerOwner listeners;
    u8 unknown_A8[0x80];
    SoundConfiguredGroups field_128;
    u8 unknown_12C[0x8];
    SoundSystemDsps field_134;
};
static_assert(sizeof(SoundSystem) == 0x138);
#pragma pack(pop)
}
