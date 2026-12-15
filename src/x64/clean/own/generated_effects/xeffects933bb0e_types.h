// xeffects933bb0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects933bb0e {
#pragma pack(push, 1)
struct ShipSystems;
struct Object_2;
struct PointEffect;
struct Object_4;
struct Object_5;
struct Object;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_11;
struct RepairTask;
struct EffectReference;
struct Object_12;
struct Object_14;
struct UnitTickableEntity;
struct RetainedReference;
struct SingleEffectEntity;
struct Bad_alloc_std;
struct Exception_std;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct CharacterString;
struct Logic_error_std;

struct ShipSystems {
    u8 unknown_0[0x2C];
    Ref<Object> object_2C;
};
static_assert(sizeof(ShipSystems) == 0x30);
struct Object_2 {
    u32 table;
    Ref<Object_4> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct PointEffect {
    s32 field_0;
    float field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
    float field_C;
};
static_assert(sizeof(PointEffect) == 0x10);
struct Object_4 {
    float field_0;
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
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_4) == 0x40);
struct Object_5 {
    u8 unknown_0[0x72C];
    Ref<Object_4> field_72C;
};
static_assert(sizeof(Object_5) == 0x730);
struct Object {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object) == 0x4);
struct Object_7 {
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
};
static_assert(sizeof(Object_7) == 0x30);
struct Object_8 {
    u8 unknown_0[0x19EC];
    s32 field_19EC;
};
static_assert(sizeof(Object_8) == 0x19F0);
struct Object_9 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct RepairTask {
    Ref<UnitTickableEntity> waterTick2c;
    Object_11 fireTick30;
};
static_assert(sizeof(RepairTask) == 0xC);
struct EffectReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EffectReference) == 0x4);
struct Object_12 {
    u8 items_0[1];
};
static_assert(sizeof(Object_12) == 0x1);
struct Object_14 {
    u8 unknown_0[0x18];
    Object_4 field_18;
};
static_assert(sizeof(Object_14) == 0x58);
struct UnitTickableEntity {
    u8 unknown_0[0x4A4];
    s32 field_4A4;
};
static_assert(sizeof(UnitTickableEntity) == 0x4A8);
struct RetainedReference {
    Ref<PointEffect> pointEffect_0;
};
static_assert(sizeof(RetainedReference) == 0x4);
struct SingleEffectEntity {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Object_4 field_CC;
    u8 unknown_10C[0xD8];
    Ref<Object_4> field_1E4;
    RetainedReference field_1E8;
};
static_assert(sizeof(SingleEffectEntity) == 0x1EC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_20 {
    s32 field_0;
    u8 unknown_4[0x40];
    u32 field_44;
};
static_assert(sizeof(Object_20) == 0x48);
struct Object_21 {
    u8 items_0[68];
    u32 field_44;
};
static_assert(sizeof(Object_21) == 0x48);
struct Object_22 {
    u8 unknown_0[0x44];
    u32 field_44;
};
static_assert(sizeof(Object_22) == 0x48);
struct Object_23 {
    float field_0;
    u8 unknown_4[0x40];
    u32 field_44;
};
static_assert(sizeof(Object_23) == 0x48);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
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
};
static_assert(sizeof(Object_25) == 0x38);
struct Object_26 {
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
};
static_assert(sizeof(Object_26) == 0x38);
struct Object_27 {
    s32 field_0;
    u8 unknown_4[0x40];
    u32 field_44;
};
static_assert(sizeof(Object_27) == 0x48);
struct Object_28 {
    s32 field_0;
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
    float field_40;
};
static_assert(sizeof(Object_28) == 0x44);
struct Object_29 {
    u8 unknown_0[0x44];
    u32 field_44;
};
static_assert(sizeof(Object_29) == 0x48);
struct Object_30 {
    u8 unknown_0[0x44];
    u32 field_44;
};
static_assert(sizeof(Object_30) == 0x48);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
#pragma pack(pop)
}
