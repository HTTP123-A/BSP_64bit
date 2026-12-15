// xsounda79930e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda79930e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct SoundChannel;
struct SoundManager;
struct Object_6;
struct Object_7;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct Object_2 {
    Ref<Object_1> field_0;
    s32 field_4;
    u32 field_8;
    Ref<Ref<Object_1>> field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct SoundChannel {
    u8 unknown_0[0x1C];
    u8 paused;
    u8 unknown_1D[0x3B];
    u8 wasSilent;
    u8 silent;
    u8 unknown_5A[0x2];
};
static_assert(sizeof(SoundChannel) == 0x5C);
struct SoundManager {
    u8 unknown_0[0x4C];
    float field_4C;
    u8 unknown_50[0x3C];
    Ref<Ref<Object_6>> field_8C;
    s32 field_90;
};
static_assert(sizeof(SoundManager) == 0x94);
struct Object_6 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x2F];
    Ref<Object_7> field_44;
};
static_assert(sizeof(Object_6) == 0x48);
struct Object_7 {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
#pragma pack(pop)
}
