// xeffects495d40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects495d40e {
#pragma pack(push, 1)
struct Object_1;
struct Record54;
struct Object_2;
struct Object_4;
struct CallbackOwner;
struct PlaneDebrisSpawner;
struct Observer;
struct MissionEntity;
struct WeightedIndex;
struct PlaneDebris;
struct Object_11;
struct Vector3f;
struct Object_14;
struct EntityPose;
struct Object_15;
struct CharacterString;
struct Logic_error_std;
struct LuaObject;
struct ShipExplosion;
struct Wreck;
struct Object_21;
struct PointEffect;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    Ref<Object_2> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Record54 {
    s32 field_0;
    Ref<Object_15> field_4;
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
    float field_44;
    float field_48;
    u8 field_4C;
    u8 unknown_4D[0x3];
    s32 field_50;
};
static_assert(sizeof(Record54) == 0x54);
struct Object_2 {
    u8 items_0[84];
    u32 field_54;
};
static_assert(sizeof(Object_2) == 0x58);
struct Object_4 {
    s32 field_0;
    Ref<Object_2> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
};
static_assert(sizeof(Object_4) == 0x54);
struct CallbackOwner {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
};
static_assert(sizeof(CallbackOwner) == 0x18);
struct PlaneDebrisSpawner {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x14];
    Object_1 field_20;
    CallbackOwner field_30;
    u8 field_48;
    u8 field_49;
    u8 unknown_4A[0x2];
    float field_4C;
};
static_assert(sizeof(PlaneDebrisSpawner) == 0x50);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
struct WeightedIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeightedIndex) == 0x4);
struct PlaneDebris {
    u8 unknown_0[0xD];
    WeightedIndex field_D;
    u8 unknown_11[0xF];
    Object_1 field_20;
    u8 unknown_30[0x14];
    Ref<EntityPose> entityPose_44;
    u8 unknown_48[0x1];
    u8 field_49;
    u8 unknown_4A[0x2];
};
static_assert(sizeof(PlaneDebris) == 0x4C);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
    float field_14;
    s32 field_18;
    float field_1C;
    float field_20;
    float field_24;
    s32 field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    Ref<WeightedIndex> weightedIndex_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    Ref<Object_1> field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
};
static_assert(sizeof(Object_11) == 0x10C);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_14 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    float field_24;
    float field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_14) == 0x3C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_14 world;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_15 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(Object_15) == 0x58);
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
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct ShipExplosion {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(ShipExplosion) == 0x8);
struct Wreck {
    u8 unknown_0[0xC4];
    s32 field_C4;
    u8 unknown_C8[0xC0];
    Ref<Object_21> field_188;
    Ref<PointEffect> pointEffect_18C;
    Ref<PointEffect> pointEffect_190;
    s32 field_194;
    float field_198;
};
static_assert(sizeof(Wreck) == 0x19C);
struct Object_21 {
    u8 unknown_0[0x48];
    float field_48;
    u8 unknown_4C[0x4];
    float field_50;
};
static_assert(sizeof(Object_21) == 0x54);
struct PointEffect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PointEffect) == 0x4);
#pragma pack(pop)
}
