// xsounda88770e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda88770e {
#pragma pack(push, 1)
struct SoundSystem;
struct SoundAuxiliaryTree;
struct Object_3;
struct Object_4;
struct SingletonLifetime;
struct Object_6;
struct Object_7;
struct Object_8;

struct SoundSystem {
    s32 vtable;
    u8 unknown_4[0x40];
    s32 fmodSystem;
    Ref<Object_7> eventGroups;
    u8 unknown_4C[0x8];
    s32 field_54;
    u8 unknown_58[0x18];
    u8 field_70;
    u8 unknown_71[0xA7];
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    u8 unknown_128[0x30];
    s32 field_158;
    s32 field_15C;
    u8 unknown_160[0x10];
    s32 field_170;
    s32 field_174;
};
static_assert(sizeof(SoundSystem) == 0x178);
struct SoundAuxiliaryTree {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundAuxiliaryTree) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    Ref<SoundSystem> soundSystem_8;
    u32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    Ref<SoundAuxiliaryTree> soundAuxiliaryTree_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct SingletonLifetime {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SingletonLifetime) == 0x4);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
#pragma pack(pop)
}
