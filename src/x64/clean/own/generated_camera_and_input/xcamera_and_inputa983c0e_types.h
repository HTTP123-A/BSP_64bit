// xcamera_and_inputa983c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_inputa983c0e {
#pragma pack(push, 1)
struct InputDeviceManager;
struct Object_4;
struct Object_5;
struct Object_6;
struct JoystickInputDevice;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;

struct InputDeviceManager {
    u8 unknown_0[0xE0];
    Ref<Object_15> field_E0;
    u8 unknown_E4[0x10];
    u8 field_F4;
    u8 unknown_F5[0x3];
};
static_assert(sizeof(InputDeviceManager) == 0xF8);
struct Object_4 {
    Ref<Object_16> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x2A4];
    u8 field_2A4;
    u8 unknown_2A5[0x3];
};
static_assert(sizeof(Object_5) == 0x2A8);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct JoystickInputDevice {
    u8 assignedSlot[548];
    String productName;
    u8 unknown_22C[0x4];
    s32 describedCount;
    u8 usedButtonSlots[104];
    u8 bindings[2184];
    Object_4 effects;
    u8 inhibited;
    u8 unknown_B2D[0xB];
    float activityDeadline;
    u8 xbox360;
    u8 unknown_B3D[0x3];
    float leftTrigger;
    float field_B44;
};
static_assert(sizeof(JoystickInputDevice) == 0xB48);
struct Object_7 {
    u8 items_0[28];
};
static_assert(sizeof(Object_7) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    u8 unknown_0[0x22C];
    s32 field_22C;
};
static_assert(sizeof(Object_9) == 0x230);
struct Object_10 {
    s32 field_0;
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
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
    Ref<Object_10> field_30;
    s32 field_34;
};
static_assert(sizeof(Object_11) == 0x38);
struct Object_12 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_13) == 0x24);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
#pragma pack(pop)
}
