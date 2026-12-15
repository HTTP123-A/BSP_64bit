// xshared74d210_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared74d210 {
#pragma pack(push, 1)
struct LandVehicle;
struct SessionMessage;
struct Object_3;
struct Object_5;
struct BSP;
struct GameEntity;
struct Metric;
struct Object_10;
struct IHashable_iostdnet;
struct BitCursor;
struct Object_12;
struct Object_13;
struct Object_14;

struct LandVehicle {
    s32 field_0;
};
static_assert(sizeof(LandVehicle) == 0x4);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0xC];
    u8 kind;
    u8 unknown_11[0x7];
    u32 name;
    u16 direction;
    u16 field_1E;
    u8 unknown_20[0xA0];
    s32 field_C0;
};
static_assert(sizeof(SessionMessage) == 0xC4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_5 {
    u8 unknown_0[0x18EC];
    s32 field_18EC;
    u8 unknown_18F0[0x8B4];
    s32 items_21A4[1];
};
static_assert(sizeof(Object_5) == 0x21A8);
struct BSP {
    u8 unknown_0[0x72C];
    u32 field_72C;
};
static_assert(sizeof(BSP) == 0x730);
struct GameEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameEntity) == 0x4);
struct Metric {
    s32 field_0;
};
static_assert(sizeof(Metric) == 0x4);
struct Object_10 {
    u8 field_0;
};
static_assert(sizeof(Object_10) == 0x1);
struct IHashable_iostdnet {
    u8 unknown_0[0x18];
    Object_10 field_18;
    u8 unknown_19[0x3];
    Ref<Object_12> field_1C;
};
static_assert(sizeof(IHashable_iostdnet) == 0x20);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xC];
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_14) == 0x24);
#pragma pack(pop)
}
