// xmission90e600_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission90e600 {
#pragma pack(push, 1)
struct Object_1;
struct LuaValue;
struct LuaObject;
struct SizedStoragePool;
struct Object_6;
struct AnimEntity;
struct Object_8;
struct Object_9;
struct StationaryProp;
struct Object_11;
struct TaggedValue;
struct Object_13;
struct GameEntity;
struct Object_15;
struct Object_16;
struct BSP;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_25;
struct ShipSystems;
struct Object_26;
struct Object_27;
struct Object_29;
struct Object_28;
struct Matrix44;
struct Object_31;
struct SoundOverlay;
struct World;
struct Object_34;
struct WarningManager;

struct Object_1 {
    Ref<Object_1> field_0;
    u8 unknown_4[0x4];
    Ref<Object_1> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x1];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_1) == 0x24);
struct LuaValue {
    s32 field_0;
    Ref<char> field_4;
};
static_assert(sizeof(LuaValue) == 0x8);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    s32 owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct AnimEntity {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
    u8 field_60;
    u8 unknown_61[0x107];
    s32 field_168;
};
static_assert(sizeof(AnimEntity) == 0x16C);
struct Object_8 {
    u8 unknown_0[0x160];
    Ref<Object_9> field_160;
};
static_assert(sizeof(Object_8) == 0x164);
struct Object_9 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct StationaryProp {
    u8 unknown_0[0x3C];
    s32 field_3C;
    u8 unknown_40[0x14];
    s32 field_54;
    s32 field_58;
    u8 field_5C;
    u8 field_5D;
    u8 unknown_5E[0x16];
    u32 field_74;
    u8 unknown_78[0x4C];
    s32 field_C4;
    u8 unknown_C8[0x88];
    float field_150;
};
static_assert(sizeof(StationaryProp) == 0x154);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct TaggedValue {
    s32 tag;
    float value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_13 {
    s32 field_0;
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct GameEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameEntity) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct BSP {
    u8 unknown_0[0x1C];
    Ref<Object_19> field_1C;
};
static_assert(sizeof(BSP) == 0x20);
struct Object_18 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x30];
    Ref<World> world_30;
};
static_assert(sizeof(Object_19) == 0x34);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_20) == 0x20);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct ShipSystems {
    Ref<Object_34> field_0;
    u8 unknown_4[0x10];
    Object_25 field_14;
};
static_assert(sizeof(ShipSystems) == 0x20);
struct Object_26 {
    s32 field_0;
    String field_4;
    float field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    u8 unknown_0[0x3E8];
    Ref<Object_28> field_3E8;
    s32 field_3EC;
};
static_assert(sizeof(Object_27) == 0x3F0);
struct Object_29 {
    u8 unknown_0[0x4];
    String field_4;
    float field_C;
    u8 unknown_10[0x4];
};
static_assert(sizeof(Object_29) == 0x14);
struct Object_28 {
    Object_29 items_0[1];
};
static_assert(sizeof(Object_28) == 0x14);
struct Matrix44 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Matrix44) == 0x40);
struct Object_31 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_31) == 0x40);
struct SoundOverlay {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundOverlay) == 0x4);
struct World {
    u8 unknown_0[0x4];
};
static_assert(sizeof(World) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
