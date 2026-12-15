// xnetwork8e0170e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork8e0170e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage55;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct BitCursor;
struct Object_8;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_19;
struct SessionMessage55Entry;
struct SessionMessage55Receive;
struct Object_21;
struct Object_22;
struct Object_23;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct SessionMessage55 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    u8 field_10;
    u8 unknown_11[0x7];
    Object_2 field_18;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(SessionMessage55) == 0x34);
struct Object_3 {
    Ref<Object_3> field_0;
    u8 unknown_4[0x4];
    Ref<Object_9> field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x21A4];
    s32 field_21A4;
};
static_assert(sizeof(Object_4) == 0x21A8);
struct Object_5 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x1];
    u16 field_A;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_8 {
    Ref<Object_12> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_9 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
    Object_10 field_20;
    s32 field_28;
};
static_assert(sizeof(Object_9) == 0x2C);
struct Object_11 {
    Ref<Object_11> field_0;
    u8 unknown_4[0x4];
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_12) == 0x178);
struct Object_14 {
    u8 unknown_0[0x1C];
    u32 field_1C;
};
static_assert(sizeof(Object_14) == 0x20);
struct Object_15 {
    float field_0;
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    float field_0;
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    float field_0;
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct SessionMessage55Entry {
    s32 vtable;
    s32 name;
    s32 field_8;
    s32 text;
    s32 field_10;
    u8 unknown_14[0xC];
    Object_19 parts;
};
static_assert(sizeof(SessionMessage55Entry) == 0x2C);
struct SessionMessage55Receive {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x1];
    u16 field_A;
    s32 field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(SessionMessage55Receive) == 0x1C);
struct Object_21 {
    u8 unknown_0[0x1C];
    u32 field_1C;
};
static_assert(sizeof(Object_21) == 0x20);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_23>> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
#pragma pack(pop)
}
