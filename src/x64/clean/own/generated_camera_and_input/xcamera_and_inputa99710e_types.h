// xcamera_and_inputa99710e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_inputa99710e {
#pragma pack(push, 1)
struct Object_3;
struct Object_4;
struct Object_5;
struct JoystickInputDevice;
struct Object_7;
struct Object_6;
struct SizedStoragePool;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_15;
struct MouseDevice;
struct MouseInputDevice;
struct MouseInput;
struct Object_18;
struct Platform;

struct Object_3 {
    u8 field_0;
    u8 unknown_1[0xB];
    u32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct JoystickInputDevice {
    s32 assignedSlot;
    u8 unknown_4[0x21C];
    Ref<Object_13> directInput;
    String productName;
    s32 objectCount;
    s32 describedCount;
    u32 usedButtonSlots;
    u8 unknown_238[0x38];
    s32 nextAxisBinding;
    s32 dataFormat;
    s32 field_278;
    s32 field_27C;
    s32 field_280;
    s32 field_284;
    s32 formatObjects;
    u8 valid;
    u8 unknown_28D[0x3];
    Ref<Object_6> objects;
    s32 previousState;
    s32 currentState;
    u8 bindings[8];
    Object_3 field_2A4;
    u8 unknown_2B4[0x420];
    u8 field_6D4;
    u8 unknown_6D5[0x43B];
    s32 effectKind;
    s32 directionMode;
    s32 feedbackAxisCount;
    s32 feedbackAxisOffsets;
    s32 field_B20;
    Object_4 effects;
    u8 inhibited;
    u8 unknown_B2D[0x3];
    s32 lastInputObject;
    u8 unknown_B34[0x4];
    float activityDeadline;
    u8 xbox360;
    u8 unknown_B3D[0x3];
};
static_assert(sizeof(JoystickInputDevice) == 0xB40);
struct Object_7 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_6 {
    u8 unknown_0[0xC];
    u8 items_C[1];
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_6) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_9 {
    u32 table;
    u8 items_4[13];
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    Ref<Object_9> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    Ref<s32> field_38;
    Ref<Object_10> field_3C;
    s32 field_40;
    s32 field_44;
    Ref<Object_11> field_48;
    s32 field_4C;
};
static_assert(sizeof(Object_12) == 0x50);
struct Object_13 {
    u32 table;
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_15 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0xFB];
    u8 field_100;
    u8 unknown_101[0x3];
};
static_assert(sizeof(Object_15) == 0x104);
struct MouseDevice {
    u8 unknown_0[0xC];
    u8 items_C[257];
    u8 unknown_10D[0x3];
};
static_assert(sizeof(MouseDevice) == 0x110);
struct MouseInputDevice {
    u8 unknown_0[0x228];
    s32 field_228;
    s32 field_22C;
    s32 doubleClickSeconds;
};
static_assert(sizeof(MouseInputDevice) == 0x234);
struct MouseInput {
    u8 unknown_0[0x20C];
    Ref<Ref<Object_18>> field_20C;
    u8 unknown_210[0x24];
    u8 field_234;
    u8 unknown_235[0x3];
};
static_assert(sizeof(MouseInput) == 0x238);
struct Object_18 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_18) == 0x38);
struct Platform {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Platform) == 0x4);
#pragma pack(pop)
}
