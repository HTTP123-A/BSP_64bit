// xeffects8581e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects8581e0 {
#pragma pack(push, 1)
struct SessionMessage;
struct BitCursor;
struct Object_3;
struct Gun;
struct Math;
struct Object_6;
struct Object_7;
struct Object_8;
struct WaterMine;
struct DebugDraw;
struct Object_11;
struct Object_12;
struct Object_13;
struct GunneryTargetRecord;
struct UnitGunneryAi;
struct Object_16;

struct SessionMessage {
    u8 unknown_0[0x1D];
    u8 field_1D;
    u8 unknown_1E[0x2];
    float entries;
    float field_24;
    float field_28;
    float position;
    s32 field_30;
    u8 field_34;
    u8 field_35;
    u8 field_36;
    u8 field_37;
    u8 unknown_38[0x8];
    Ref<Object_3> field_40;
};
static_assert(sizeof(SessionMessage) == 0x44);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Gun {
    u8 unknown_0[0x3F4];
    Ref<Object_7> gunClass;
};
static_assert(sizeof(Gun) == 0x3F8);
struct Math {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Math) == 0x4);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_7) == 0x84);
struct Object_8 {
    u8 unknown_0[0x50];
    s32 field_50;
    u8 unknown_54[0xC];
    float field_60;
};
static_assert(sizeof(Object_8) == 0x64);
struct WaterMine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WaterMine) == 0x4);
struct DebugDraw {
    float items_0[1];
    u32 field_4;
    u8 unknown_8[0x4];
    float items_C[1];
};
static_assert(sizeof(DebugDraw) == 0x10);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct GunneryTargetRecord {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(GunneryTargetRecord) == 0x20);
struct UnitGunneryAi {
    s32 field_0;
};
static_assert(sizeof(UnitGunneryAi) == 0x4);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
#pragma pack(pop)
}
