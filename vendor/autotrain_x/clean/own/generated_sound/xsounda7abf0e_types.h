// xsounda7abf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7abf0e {
#pragma pack(push, 1)
struct SoundManager;
struct Object_2;
struct Object_4;
struct Object_3;
struct Object_5;
struct SoundListenerTable;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct SoundSystem;
struct Object_12;
struct Object_13;

struct SoundManager {
    u8 unknown_0[0x38];
    Ref<Object_10> field_38;
    s32 field_3C;
    u8 unknown_40[0x58];
    Ref<Object_2> field_98;
    s32 field_9C;
};
static_assert(sizeof(SoundManager) == 0xA0);
struct Object_2 {
    Ref<Object_3> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_3 {
    u8 unknown_0[0x10];
    float field_10;
    float field_14;
    Object_4 field_18;
};
static_assert(sizeof(Object_3) == 0x20);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct SoundListenerTable {
    u8 unknown_0[0x8];
    Ref<Object_7> strings;
    s32 field_C;
    u8 unknown_10[0x50];
    Ref<Object_8> field_60;
    s32 field_64;
};
static_assert(sizeof(SoundListenerTable) == 0x68);
struct Object_7 {
    Ref<Object_8> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x8];
    Ref<u8> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct SoundSystem {
    u8 unknown_0[0x128];
    Ref<Object_13> field_128;
    s32 field_12C;
};
static_assert(sizeof(SoundSystem) == 0x130);
struct Object_12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
#pragma pack(pop)
}
