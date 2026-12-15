// xcamera_and_inputa92840e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_inputa92840e {
#pragma pack(push, 1)
struct InputActions;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct InputManager;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct InputAction;
struct Object_13;
struct Object_14;
struct Object_15;
struct InputBinding;
struct Object_17;
struct InputBindingVector;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;

struct InputActions {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    s32 field_8;
};
static_assert(sizeof(InputActions) == 0xC);
struct Object_2 {
    u8 unknown_0[0x10];
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x18];
    u32 field_30;
};
static_assert(sizeof(Object_2) == 0x34);
struct Object_3 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0x8];
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_4) == 0x2C);
struct Object_5 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct InputManager {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(InputManager) == 0x8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    s32 field_0;
    u8 unknown_4[0x30];
    u32 field_34;
};
static_assert(sizeof(Object_9) == 0x38);
struct Object_10 {
    s32 field_0;
    u8 unknown_4[0x30];
    u32 field_34;
};
static_assert(sizeof(Object_10) == 0x38);
struct Object_12 {
    Ref<Object_22> field_0;
};
static_assert(sizeof(Object_12) == 0x4);
struct InputAction {
    u32 table;
    s32 holdTime24;
    u8 down28;
    u8 field_9;
    u8 field_A;
    u8 field_B;
    u8 currentHold;
    u8 field_D;
    u8 field_E;
    u8 field_F;
    Object_12 currentDown;
    s32 listener;
    float hasListener;
    float field_1C;
    float field_20;
    float value;
    u8 field_28;
    u8 unknown_29[0x3];
    Ref<InputAction> inputAction_2C;
};
static_assert(sizeof(InputAction) == 0x30);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct InputBinding {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x2];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    Object_13 field_18;
    Object_13 field_24;
    float field_30;
};
static_assert(sizeof(InputBinding) == 0x34);
struct Object_17 {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x2];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    Object_13 field_18;
    Object_13 field_24;
    float field_30;
};
static_assert(sizeof(Object_17) == 0x34);
struct InputBindingVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(InputBindingVector) == 0xC);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_19) == 0x14);
struct Object_20 {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x2];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 field_14;
    u8 unknown_15[0x3];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    float field_30;
};
static_assert(sizeof(Object_20) == 0x34);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x2];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    Object_13 field_18;
    Object_13 field_24;
    float field_30;
    u32 field_34;
};
static_assert(sizeof(Object_22) == 0x38);
#pragma pack(pop)
}
