// xaia1f5e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia1f5e0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct AiGroup;
struct Object_6;
struct Object_7;
struct Ai;
struct Object_9;
struct EntityPose;
struct Object_12;
struct Object_13;
struct AiDebug;
struct AiCommand;
struct Object_15;
struct SizedStoragePool;
struct Object_18;
struct Object_19;
struct EntityCommand;
struct AiController;
struct Object_22;
struct Object_23;
struct Object_24;

struct Object_1 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    Ref<Object_2> field_0;
    u8 unknown_4[0x4];
    Ref<Object_2> field_8;
    u8 unknown_C[0x8];
    Ref<Object_3> field_14;
    s32 field_18;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_2) == 0x20);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct AiGroup {
    Ref<AiGroup> vtable;
    u8 unknown_4[0x4];
    Ref<EntityPose> place;
    u8 unknown_C[0x562C];
    s32 field_5638;
    u8 unknown_563C[0x4];
    Ref<AiGroup> aiGroup_5640;
    s32 field_5644;
    u8 unknown_5648[0x4];
    Ref<Object_7> field_564C;
    u8 unknown_5650[0x8];
    s32 field_5658;
};
static_assert(sizeof(AiGroup) == 0x565C);
struct Object_6 {
    u8 unknown_0[0x564C];
    Ref<Object_23> field_564C;
};
static_assert(sizeof(Object_6) == 0x5650);
struct Object_7 {
    u32 table;
    Ref<AiGroup> aiGroup_4;
    u8 unknown_8[0x14];
    Ref<AiGroup> aiGroup_1C;
};
static_assert(sizeof(Object_7) == 0x20);
struct Ai {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Ai) == 0xC);
struct Object_9 {
    u8 unknown_0[0x1F0];
    float field_1F0;
};
static_assert(sizeof(Object_9) == 0x1F4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 field_FC;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_12 {
    Ref<AiGroup> aiGroup_0;
    u8 unknown_4[0xA8];
    u32 field_AC;
};
static_assert(sizeof(Object_12) == 0xB0);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<AiGroup> aiGroup_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct AiDebug {
    u8 unknown_0[0xA8];
    Object_12 field_A8;
    u8 unknown_158[0x54A8];
    s32 field_5600;
    s32 field_5604;
    s32 field_5608;
    Ref<AiGroup> aiGroup_560C;
    u8 unknown_5610[0x2C];
    Object_13 field_563C;
    s32 field_5644;
    u8 unknown_5648[0x4];
    Ref<Object_24> field_564C;
    u8 unknown_5650[0x8];
    s32 field_5658;
    u8 field_565C;
    u8 unknown_565D[0x3];
};
static_assert(sizeof(AiDebug) == 0x5660);
struct AiCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AiCommand) == 0x4);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_18 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<AiGroup> aiGroup_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct EntityCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityCommand) == 0x4);
struct AiController {
    u8 unknown_0[0x170];
    u32 field_170;
};
static_assert(sizeof(AiController) == 0x174);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
#pragma pack(pop)
}
