// xeffects6ebc10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects6ebc10e {
#pragma pack(push, 1)
struct SessionMessage;
struct BitCursor;
struct FogCloudModel;
struct GameGrid;
struct Object_5;
struct FlagCloth;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct UnitPartEffectPointers;
struct UnitPartEffect;
struct Object_23;
struct PointEffect;
struct Object_25;
struct EffectHandle;

struct SessionMessage {
    u8 unknown_0[0x1C];
    u8 direction;
    u8 unknown_1D[0x3];
    u16 entries;
    u8 unknown_22[0x2];
    s32 field_24;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct FogCloudModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FogCloudModel) == 0x4);
struct GameGrid {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    s32 field_3C;
    s32 field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    u8 unknown_5C[0x8];
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    s32 field_74;
    Ref<Object_18> field_78;
    Ref<Object_19> field_7C;
};
static_assert(sizeof(GameGrid) == 0x80);
struct Object_5 {
    s32 field_0;
    s32 field_4;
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
};
static_assert(sizeof(Object_5) == 0x38);
struct FlagCloth {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_10> field_8;
    u8 unknown_C[0x10];
    Ref<Object_11> field_1C;
    u8 unknown_20[0x1C];
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0x20];
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    u8 unknown_74[0x4];
    Ref<Object_9> field_78;
};
static_assert(sizeof(FlagCloth) == 0x7C);
struct Object_7 {
    u8 unknown_0[0x30];
    Ref<Object_8> field_30;
};
static_assert(sizeof(Object_7) == 0x34);
struct Object_8 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x8];
    s32 field_1C;
    u8 unknown_20[0x8];
    s32 field_28;
    u8 unknown_2C[0x8];
    s32 field_34;
    Ref<Object_13> field_38;
    Ref<Object_14> field_3C;
    Ref<Object_15> field_40;
    Ref<Object_16> field_44;
};
static_assert(sizeof(Object_9) == 0x48);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    Vec3 items_0[1];
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    u8 unknown_20[0x8];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
};
static_assert(sizeof(Object_20) == 0x38);
struct UnitPartEffectPointers {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(UnitPartEffectPointers) == 0x8);
struct UnitPartEffect {
    u32 table;
    UnitPartEffectPointers field_4;
    s32 field_C;
    u8 unknown_10[0x190];
    Ref<Ref<UnitPartEffect>> field_1A0;
    s32 field_1A4;
};
static_assert(sizeof(UnitPartEffect) == 0x1A8);
struct Object_23 {
    u32 table;
    Ref<Object_25> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_23) == 0x14);
struct PointEffect {
    Ref<Object_23> field_0;
};
static_assert(sizeof(PointEffect) == 0x4);
struct Object_25 {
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
static_assert(sizeof(Object_25) == 0x40);
struct EffectHandle {
    Ref<UnitPartEffect> unitPartEffect_0;
    s32 field_4;
};
static_assert(sizeof(EffectHandle) == 0x8);
#pragma pack(pop)
}
