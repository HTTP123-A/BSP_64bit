// xcamera_and_inputa93750e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_inputa93750e {
#pragma pack(push, 1)
struct InputManager;
struct Object_3;
struct InputBindingVector;
struct InputAction;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_14;
struct Object_13;
struct Object_15;
struct Object_16;

struct InputManager {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(InputManager) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct InputBindingVector {
    Ref<s32> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(InputBindingVector) == 0xC);
struct InputAction {
    u8 previousDown20;
    u8 unknown_1[0x3];
    Object_3 holdTime24;
    InputBindingVector currentDown;
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    u8 unknown_24[0x8];
    Ref<Object_7> field_2C;
};
static_assert(sizeof(InputAction) == 0x30);
struct Object_5 {
    u8 unknown_0[0x1];
    u8 field_1;
    u8 unknown_2[0x2];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x18];
    float field_30;
};
static_assert(sizeof(Object_5) == 0x34);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x2];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    Ref<Object_9> field_2C;
};
static_assert(sizeof(Object_8) == 0x30);
struct Object_9 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 field_B;
    u8 field_C;
    u8 field_D;
    u8 field_E;
    u8 field_F;
    u8 field_10;
    u8 field_11;
    u8 field_12;
    u8 field_13;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_9) == 0x24);
struct Object_10 {
    u8 unknown_0[0x4];
    Object_3 field_4;
    InputBindingVector field_10;
    u8 unknown_1C[0x10];
    Ref<Object_11> field_2C;
};
static_assert(sizeof(Object_10) == 0x30);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x2];
    Object_3 field_4;
    InputBindingVector field_10;
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    Ref<Object_15> field_2C;
};
static_assert(sizeof(Object_12) == 0x30);
struct Object_14 {
    Ref<Object_16> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_13 {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x2];
    Object_14 field_4;
    u8 unknown_C[0x4];
    Object_6 field_10;
    u8 unknown_18[0x4];
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    Ref<Object_15> field_2C;
};
static_assert(sizeof(Object_13) == 0x30);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
#pragma pack(pop)
}
