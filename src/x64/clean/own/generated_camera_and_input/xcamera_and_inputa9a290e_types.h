// xcamera_and_inputa9a290e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_inputa9a290e {
#pragma pack(push, 1)
struct MouseInputDevice;
struct Object_2;
struct Object_3;
struct KeyboardInputDevice;
struct Object_5;
struct Object_6;
struct Object_7;
struct XInputDevice;
struct MouseDevice;
struct Platform;

struct MouseInputDevice {
    s32 assignedSlot;
    s32 currentDown;
    u8 unknown_8[0x4];
    u32 field_C;
    u8 unknown_10[0xFC];
    u32 field_10C;
    u8 unknown_110[0xFC];
    Ref<Object_3> sample;
    u8 field_210;
    u8 unknown_211[0x17];
    s32 field_228;
    s32 field_22C;
    s32 doubleClickSeconds;
    u8 globals;
    u8 field_235;
    u8 unknown_236[0x2];
    float field_238;
};
static_assert(sizeof(MouseInputDevice) == 0x23C);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct KeyboardInputDevice {
    s32 assignedSlot;
    u8 unknown_4[0x308];
    Ref<Object_6> field_30C;
};
static_assert(sizeof(KeyboardInputDevice) == 0x310);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u32 table;
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_7) == 0x38);
struct XInputDevice {
    u32 table;
    u8 unknown_4[0x21C];
    s32 userIndex;
    u8 unknown_224[0x4];
    s32 state;
    s32 field_22C;
    s32 field_230;
    s32 field_234;
    s32 vibration;
    u8 connected;
    u8 unknown_23D[0x3];
};
static_assert(sizeof(XInputDevice) == 0x240);
struct MouseDevice {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MouseDevice) == 0x4);
struct Platform {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Platform) == 0x4);
#pragma pack(pop)
}
