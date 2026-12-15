// xcamera_and_inputa917e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_inputa917e0e {
#pragma pack(push, 1)
struct Object_3;
struct Object_2;
struct InputBackend;
struct Object_4;
struct Object_5;
struct InputAction;
struct Object_7;
struct Object_8;
struct InputActionListener;
struct InputManagerBase;
struct InputManager;
struct Object_13;
struct Object_14;
struct Object_15;

struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_2 {
    u8 unknown_0[0x68];
    s32 field_68;
    u8 unknown_6C[0x10];
    Object_3 field_7C;
};
static_assert(sizeof(Object_2) == 0x88);
struct InputBackend {
    u8 items_0[36];
};
static_assert(sizeof(InputBackend) == 0x24);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct InputAction {
    u8 unknown_0[0xB];
    u8 field_B;
    u8 unknown_C[0x4];
    Ref<Object_8> currentDown;
    s32 listener;
    u8 unknown_18[0x4];
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    float value;
    u8 field_28;
    u8 unknown_29[0x3];
    Ref<Object_7> field_2C;
    u32 field_30;
};
static_assert(sizeof(InputAction) == 0x34);
struct Object_7 {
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
static_assert(sizeof(Object_7) == 0x24);
struct Object_8 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x1F];
    u32 field_34;
};
static_assert(sizeof(Object_8) == 0x38);
struct InputActionListener {
    s32 pressed;
};
static_assert(sizeof(InputActionListener) == 0x4);
struct InputManagerBase {
    s32 field_0;
};
static_assert(sizeof(InputManagerBase) == 0x4);
struct InputManager {
    u8 unknown_0[0x4];
    Ref<InputAction> inputAction_4;
    u32 field_8;
    u8 unknown_C[0x4];
    Ref<s32> field_10;
};
static_assert(sizeof(InputManager) == 0x14);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x18];
    float field_30;
};
static_assert(sizeof(Object_15) == 0x34);
#pragma pack(pop)
}
