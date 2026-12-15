// xnetwork7b32b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork7b32b0e {
#pragma pack(push, 1)
struct Path;
struct NetPath;
struct UnitList;
struct Object_3;
struct Object_5;
struct SessionMessage;
struct IndexBlock;
struct Object_8;

struct Path {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Path) == 0x4);
struct NetPath {
    u8 unknown_0[0x30];
    Ref<Object_3> field_30;
    u8 unknown_34[0x8C];
    s32 field_C0;
    u8 unknown_C4[0x24C];
    Path field_310;
};
static_assert(sizeof(NetPath) == 0x314);
struct UnitList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitList) == 0x4);
struct Object_3 {
    u8 unknown_0[0x30];
    UnitList field_30;
    Ref<Object_5> field_34;
    u8 unknown_38[0x34C];
    UnitList field_384;
    Ref<Object_5> field_388;
};
static_assert(sizeof(Object_3) == 0x38C);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    Ref<NetPath> netPath_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    float entries;
    float field_24;
    float field_28;
    float position;
    float field_30;
    float field_34;
    float field_38;
    u8 unknown_3C[0xD8];
    s32 field_114;
    s32 field_118;
    s32 field_11C;
};
static_assert(sizeof(SessionMessage) == 0x120);
struct IndexBlock {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x10];
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    u8 unknown_48[0xC];
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    u8 unknown_60[0xC];
    s32 field_6C;
    s32 field_70;
    s32 field_74;
};
static_assert(sizeof(IndexBlock) == 0x78);
struct Object_8 {
    u8 unknown_0[0xBA0];
    float field_BA0;
    float field_BA4;
    float field_BA8;
};
static_assert(sizeof(Object_8) == 0xBAC);
#pragma pack(pop)
}
