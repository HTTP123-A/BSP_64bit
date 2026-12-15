// xsounda882c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda882c0e {
#pragma pack(push, 1)
struct SoundSystem;
struct SingletonLifetime;
struct Object_3;
struct Object_5;
struct SoundAuxiliaryTree;
struct Object_6;
struct Object_8;
struct SoundSampleCache;

struct SoundSystem {
    s32 vtable;
    u8 unknown_4[0x170];
    s32 field_174;
};
static_assert(sizeof(SoundSystem) == 0x178);
struct SingletonLifetime {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SingletonLifetime) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct SoundAuxiliaryTree {
    s32 field_0;
    Object_5 field_4;
};
static_assert(sizeof(SoundAuxiliaryTree) == 0x10);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_6) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct SoundSampleCache {
    s32 field_0;
    Object_8 field_4;
};
static_assert(sizeof(SoundSampleCache) == 0x10);
#pragma pack(pop)
}
