// xnetwork93a2c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork93a2c0e {
#pragma pack(push, 1)
struct SessionMessage9B;
struct Object_3;
struct Object_4;
struct Object_5;
struct SessionMessage66;
struct BitCursor;
struct SessionScalar98Message7D;
struct SessionMessageE5;
struct SessionMessageE6;
struct Session;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_15;
struct Object_14;
struct Object_16;

struct SessionMessage9B {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    s32 field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(SessionMessage9B) == 0x2C);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct SessionMessage66 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    s32 field_18;
    s32 field_1C;
    u16 field_20;
    u8 unknown_22[0x2];
    Object_3 field_24;
    s32 field_2C;
    u8 unknown_30[0x4];
    Object_4 field_34;
    s32 field_3C;
    u8 unknown_40[0x4];
    Object_5 field_44;
    s32 field_4C;
    u8 unknown_50[0x4];
    u16 field_54;
    u8 field_56;
    u8 unknown_57[0x1];
    u32 field_58;
};
static_assert(sizeof(SessionMessage66) == 0x5C);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionScalar98Message7D {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
};
static_assert(sizeof(SessionScalar98Message7D) == 0x24);
struct SessionMessageE5 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(SessionMessageE5) == 0x1C);
struct SessionMessageE6 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 field_18;
};
static_assert(sizeof(SessionMessageE6) == 0x1C);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_11 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_11) == 0x1C);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    Ref<Object_14> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_15 {
    Ref<Object_15> field_0;
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    Object_15 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_14) == 0x1C);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
#pragma pack(pop)
}
