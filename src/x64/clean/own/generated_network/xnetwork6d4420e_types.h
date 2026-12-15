// xnetwork6d4420e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork6d4420e {
#pragma pack(push, 1)
struct AirOpsStockSnapshot;
struct SessionMessage;
struct Object_4;
struct Object_3;
struct BitCursor;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;

struct AirOpsStockSnapshot {
    s32 field_0;
    float field_4;
    float field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(AirOpsStockSnapshot) == 0x28);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x10C];
    AirOpsStockSnapshot field_110;
    u32 field_138;
    Ref<Object_3> field_13C;
    float field_140;
    float field_144;
};
static_assert(sizeof(SessionMessage) == 0x148);
struct Object_4 {
    u16 field_0;
    s32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_3 {
    u8 items_0[1];
    u8 unknown_1[0x1];
    u8 items_2[1];
    u8 unknown_3[0x1];
    u8 items_4[1];
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_3) == 0x8);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_6 {
    u8 unknown_0[0x318];
    float field_318;
    float field_31C;
    float field_320;
    u8 unknown_324[0xB4];
    Ref<Object_12> field_3D8;
    u8 unknown_3DC[0x7C];
    u8 field_458;
    u8 unknown_459[0xDF];
    Ref<Object_7> field_538;
    u8 unknown_53C[0x1F0];
    u32 field_72C;
    u8 unknown_730[0x100];
    Ref<Object_8> field_830;
    u32 field_834;
};
static_assert(sizeof(Object_6) == 0x838);
struct Object_7 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_7) == 0x74);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    s32 field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    u8 unknown_C[0x8];
    Ref<Object_11> field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_12) == 0x178);
#pragma pack(pop)
}
