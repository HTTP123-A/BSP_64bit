// xsounda7b750e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7b750e {
#pragma pack(push, 1)
struct Object_1;
struct SoundGroupEffectPointers;
struct Object_3;
struct Object_5;
struct SoundSystem;
struct Object_6;
struct Object_7;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct SoundGroupEffectPointers {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundGroupEffectPointers) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_5 {
    Ref<Object_6> field_0;
    u32 field_4;
    u8 unknown_8[0x4];
    Ref<Object_7> field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct SoundSystem {
    u8 unknown_0[0x74];
    Object_5 field_74;
};
static_assert(sizeof(SoundSystem) == 0x84);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
#pragma pack(pop)
}
