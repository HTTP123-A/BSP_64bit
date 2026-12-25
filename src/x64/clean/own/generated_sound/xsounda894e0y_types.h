// xsounda894e0y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda894e0y {
#pragma pack(push, 1)
struct SoundEvent;
struct SoundSystem;
struct Object_3;
struct Object_4;

struct SoundEvent {
    u8 unknown_0[0x4C];
    Ref<Object_4> sample;
    u8 unknown_50[0x4];
    s32 handle;
    u8 unknown_58[0x10];
    s32 field_68;
};
static_assert(sizeof(SoundEvent) == 0x6C);
struct SoundSystem {
    u8 unknown_0[0x4];
    float field_4;
    u8 unknown_8[0x40];
    Ref<Object_3> eventGroups;
    u8 unknown_4C[0xF4];
    s32 field_140;
};
static_assert(sizeof(SoundSystem) == 0x144);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x64];
    s32 field_64;
};
static_assert(sizeof(Object_4) == 0x68);
#pragma pack(pop)
}
