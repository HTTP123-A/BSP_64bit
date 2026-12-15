// xcamera_and_input4bf010e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input4bf010e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct GameInputContexts;
struct InputManager;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct CharacterString;
struct Logic_error_std;
struct Object_13;
struct Bad_alloc_std;
struct Object_15;
struct Object_16;
struct Object_17;

struct Object_1 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct GameInputContexts {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(GameInputContexts) == 0x8);
struct InputManager {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(InputManager) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    Ref<s32> field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    Ref<Object_8> field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_1> field_4;
    Ref<Object_1> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_1> field_4;
    Ref<Object_1> field_8;
    Ref<Object_1> field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    Ref<Object_16> field_0;
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    Ref<Object_16> field_0;
};
static_assert(sizeof(Object_17) == 0x4);
#pragma pack(pop)
}
