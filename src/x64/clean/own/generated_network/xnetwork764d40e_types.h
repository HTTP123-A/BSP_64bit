// xnetwork764d40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork764d40e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct SessionMessage36;
struct BitCursor;
struct Object_5;
struct SessionMessage92;
struct SessionMessage;
struct Object_9;
struct SessionMessage67;

struct Object_2 {
    u16 field_0;
};
static_assert(sizeof(Object_2) == 0x2);
struct Object_3 {
    u8 field_0;
    u8 unknown_1[0x2];
    u8 field_3;
};
static_assert(sizeof(Object_3) == 0x4);
struct SessionMessage36 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    Object_2 maximum00d7a248;
    u8 unknown_1A[0x2];
    Object_3 field_1C;
    u8 field_20;
    Object_3 field_21;
    u8 field_25;
    u16 field_26;
    s32 field_28;
    Vec3 field_2C;
    float field_38;
};
static_assert(sizeof(SessionMessage36) == 0x3C);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_5 {
    u8 unknown_0[0x2];
    Object_3 field_2;
    u8 unknown_6[0x2];
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct SessionMessage92 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x7];
    u16 field_24;
    u16 field_26;
    s32 field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(SessionMessage92) == 0x3C);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    String name;
    s32 entries;
    s32 field_24;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct Object_9 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_9) == 0x18F0);
struct SessionMessage67 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(SessionMessage67) == 0x24);
#pragma pack(pop)
}
