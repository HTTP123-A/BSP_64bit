// xcamera_and_inputa943d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_inputa943d0 {
#pragma pack(push, 1)
struct InputDevice;
struct KeyboardInputDevice;
struct Bad_alloc_std;
struct Exception_std;
struct JoystickObject;
struct MouseDevice;
struct MouseInputDevice;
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
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct GuiNamedWidgetEntry;
struct Object_41;
struct Object_42;

struct InputDevice {
    s32 assignedSlot;
    s32 field_4;
    u8 unknown_8[0x4];
    u32 field_C;
    u8 unknown_10[0xFC];
    u32 field_10C;
};
static_assert(sizeof(InputDevice) == 0x110);
struct KeyboardInputDevice {
    s32 assignedSlot;
};
static_assert(sizeof(KeyboardInputDevice) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct JoystickObject {
    s32 name;
    s32 field_4;
};
static_assert(sizeof(JoystickObject) == 0x8);
struct MouseDevice {
    s32 field_0;
};
static_assert(sizeof(MouseDevice) == 0x4);
struct MouseInputDevice {
    s32 assignedSlot;
};
static_assert(sizeof(MouseInputDevice) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    Ref<Object_41> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_42> items_0[1];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_19> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<Object_31> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<Object_31> field_0;
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct GuiNamedWidgetEntry {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(GuiNamedWidgetEntry) == 0xC);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
#pragma pack(pop)
}
