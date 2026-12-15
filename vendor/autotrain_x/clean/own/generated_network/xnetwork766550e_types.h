// xnetwork766550e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork766550e {
#pragma pack(push, 1)
struct SessionMessage;
struct Object_3;
struct Object_4;
struct NetEntityCreateMessage;
struct SessionMessage66;
struct Object_7;
struct Object_8;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    String name;
    u8 unknown_20[0x10C];
    s32 field_12C;
    u8 unknown_130[0x8];
    s32 field_138;
    s32 field_13C;
    s32 field_140;
    u8 unknown_144[0x4];
    s32 field_148;
    s32 field_14C;
    s32 field_150;
};
static_assert(sizeof(SessionMessage) == 0x154);
struct Object_3 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_3) == 0x18F0);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct NetEntityCreateMessage {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x31];
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    u8 unknown_58[0x68];
    s32 field_C0;
};
static_assert(sizeof(NetEntityCreateMessage) == 0xC4);
struct SessionMessage66 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u8 unknown_18[0x10];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0x4];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
};
static_assert(sizeof(SessionMessage66) == 0x54);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
#pragma pack(pop)
}
