// xmenu4258d0y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4258d0y {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct ClockTimestamp;
struct EntityPose;
struct Object_5;
struct Unit;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;

struct Object_1 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct ClockTimestamp {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ClockTimestamp) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    u32 field_FC;
    u8 unknown_100[0xF8];
    u8 items_1F8[1];
    u8 unknown_1F9[0x3];
};
static_assert(sizeof(EntityPose) == 0x1FC);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_7 {
    u8 unknown_0[0x18CC];
    Ref<Object_11> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_7) == 0x18F0);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u32 table;
    u8 unknown_4[0x375];
    u8 field_379;
    u8 unknown_37A[0x2];
};
static_assert(sizeof(Object_9) == 0x37C);
struct Object_10 {
    u8 unknown_0[0x16C];
    s32 field_16C;
};
static_assert(sizeof(Object_10) == 0x170);
struct Object_11 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_11) == 0x2C);
#pragma pack(pop)
}
