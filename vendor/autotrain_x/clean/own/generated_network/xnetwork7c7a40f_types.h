// xnetwork7c7a40f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork7c7a40f {
#pragma pack(push, 1)
struct Math;
struct SessionMessage;
struct BitCursor;
struct Object_4;
struct Object_5;
struct IndexBlock;
struct Object_7;

struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct SessionMessage {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x14];
    Ref<IndexBlock> direction;
    float entries;
    float field_24;
    float field_28;
    float position;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    u8 unknown_4C[0x2];
    u8 field_4E;
    u8 unknown_4F[0x1];
    float field_50;
    float field_54;
    float field_58;
    Math field_5C;
    Math field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    u8 field_74;
    u8 field_75;
    u8 unknown_76[0x2];
    s32 field_78;
    u8 unknown_7C[0x10];
    u8 field_8C;
    u8 unknown_8D[0x7];
    s32 field_94;
    u8 unknown_98[0x4];
    u8 field_9C;
    u8 field_9D;
    u8 field_9E;
    u8 field_9F;
    u8 field_A0;
    u8 unknown_A1[0x3];
};
static_assert(sizeof(SessionMessage) == 0xA4);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_4 {
    float field_0;
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    float field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct IndexBlock {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0xC];
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    float field_48;
    float field_4C;
    float field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    float field_60;
    float field_64;
    float field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    float field_78;
    float field_7C;
    float field_80;
};
static_assert(sizeof(IndexBlock) == 0x84);
struct Object_7 {
    u8 unknown_0[0x51C];
    s32 field_51C;
};
static_assert(sizeof(Object_7) == 0x520);
#pragma pack(pop)
}
