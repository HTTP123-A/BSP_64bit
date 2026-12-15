// xcamera_and_inputa95890e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_inputa95890e {
#pragma pack(push, 1)
struct Object_2;
struct GamepadForce;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct GamepadInputDevice;
struct Object_13;
struct KeyboardInputDevice;
struct InputDeviceManager;
struct InputGuidVector;
struct InputDeviceTable;
struct Object_18;
struct JoystickInputDevice;
struct SizedStoragePool;
struct MouseInputDevice;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct GamepadForce {
    s32 field_0;
    u8 unknown_4[0x208];
    Object_2 field_20C;
};
static_assert(sizeof(GamepadForce) == 0x218);
struct Object_3 {
    Ref<Object_2> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u8 unknown_C[0x4];
    Ref<Object_5> field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    s32 field_0;
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0xB8];
    Ref<Ref<GamepadForce>> field_B8;
    s32 field_BC;
};
static_assert(sizeof(Object_9) == 0xC0);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Ref<GamepadForce>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct GamepadInputDevice {
    s32 assignedSlot;
    s32 currentDown;
    u8 unknown_8[0x4];
    u32 field_C;
    u8 unknown_10[0xFC];
    u32 field_10C;
    u8 unknown_110[0xFC];
    Object_12 field_20C;
    float field_218;
    float field_21C;
};
static_assert(sizeof(GamepadInputDevice) == 0x220);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_13) == 0x18);
struct KeyboardInputDevice {
    u32 table;
    s32 currentDown;
    u8 unknown_8[0x4];
    u32 field_C;
    u8 unknown_10[0xFC];
    u32 field_10C;
    u8 unknown_110[0xFC];
    u32 field_20C;
};
static_assert(sizeof(KeyboardInputDevice) == 0x210);
struct InputDeviceManager {
    s32 field_0;
    u8 unknown_4[0xE4];
    s32 field_E8;
    s32 field_EC;
    s32 field_F0;
    u8 field_F4;
    u8 unknown_F5[0x3];
};
static_assert(sizeof(InputDeviceManager) == 0xF8);
struct InputGuidVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(InputGuidVector) == 0xC);
struct InputDeviceTable {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1C];
    s32 field_24;
    u8 unknown_28[0x1C];
    s32 items_44[40];
    InputGuidVector field_E4;
    u8 unknown_F0[0x4];
    u8 field_F4;
    u8 unknown_F5[0x3];
};
static_assert(sizeof(InputDeviceTable) == 0xF8);
struct Object_18 {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x1C];
    s32 field_24;
    u8 unknown_28[0x104];
    u32 field_12C;
};
static_assert(sizeof(Object_18) == 0x130);
struct JoystickInputDevice {
    u8 unknown_0[0x4];
};
static_assert(sizeof(JoystickInputDevice) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MouseInputDevice {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MouseInputDevice) == 0x4);
#pragma pack(pop)
}
