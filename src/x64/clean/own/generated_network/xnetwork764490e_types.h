// xnetwork764490e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork764490e {
#pragma pack(push, 1)
struct SessionMessage;
struct Object_2;
struct LuaBinding;
struct Object_5;
struct SessionMessage36;
struct BitCursor;
struct Transform;
struct SessionMessage88;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    float direction;
    float entries;
    float field_24;
    float field_28;
    float position;
    float field_30;
    u8 field_34;
    u8 unknown_35[0x3];
};
static_assert(sizeof(SessionMessage) == 0x38);
struct Object_2 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_2) == 0x18F0);
struct LuaBinding {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(LuaBinding) == 0x14);
struct Object_5 {
    s32 field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct SessionMessage36 {
    s32 slots;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 numeric;
    s32 maximum00d7a248;
    s32 field_1C;
    Object_5 field_20;
    s32 field_24;
};
static_assert(sizeof(SessionMessage36) == 0x28);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xB3];
    float field_110;
    float field_114;
    float field_118;
    u8 unknown_11C[0x4];
    float field_120;
    float field_124;
    float field_128;
    u8 unknown_12C[0x98];
    float field_1C4;
};
static_assert(sizeof(Transform) == 0x1C8);
struct SessionMessage88 {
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
static_assert(sizeof(SessionMessage88) == 0x3C);
#pragma pack(pop)
}
