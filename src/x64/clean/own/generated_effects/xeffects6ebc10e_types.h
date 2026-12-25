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
