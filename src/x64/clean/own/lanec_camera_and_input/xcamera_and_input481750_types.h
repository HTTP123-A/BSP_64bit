// xcamera_and_input481750_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input481750 {
#pragma pack(push, 1)
struct PodPointerArray;
struct BSP;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct LegacySboString;
struct BotDiveBomb;
struct Vector3f;
struct Object_15;
struct EntityPose;
struct Object_17;
struct UnitTickableEntity;
struct HitRecord;
struct GameplayModifiers;
struct Object_21;
struct Bad_alloc_std;
struct Exception_std;
struct CharacterString;
struct Logic_error_std;
struct Object_26;
struct Object_27;
struct Object_28;
struct Entity;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct FrameTargets;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;

struct PodPointerArray {
    s32 data;
};
static_assert(sizeof(PodPointerArray) == 0x4);
struct BSP {
    u8 unknown_0[0x54];
    u8 field_54;
    u8 unknown_55[0x3];
    Ref<Object_26> field_58;
};
static_assert(sizeof(BSP) == 0x5C);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    BSP field_8;
};
static_assert(sizeof(Object_3) == 0x64);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    s32 field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    Ref<Object_10> field_0;
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(LegacySboString) == 0x20);
struct BotDiveBomb {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(BotDiveBomb) == 0x8);
struct Vector3f {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0xB94];
    float field_C64;
    float field_C68;
};
static_assert(sizeof(EntityPose) == 0xC6C);
struct Object_17 {
    u8 unknown_0[0x48];
    Ref<float> field_48;
};
static_assert(sizeof(Object_17) == 0x4C);
struct UnitTickableEntity {
    u8 unknown_0[0x354];
    Ref<Object_46> field_354;
    u8 unknown_358[0x10];
    float field_368;
    u8 unknown_36C[0x84];
    Ref<UnitTickableEntity> unitTickableEntity_3F0;
};
static_assert(sizeof(UnitTickableEntity) == 0x3F4);
struct HitRecord {
    u8 unit[84];
};
static_assert(sizeof(HitRecord) == 0x54);
struct GameplayModifiers {
    u8 unknown_0[0xA0];
    s32 field_A0;
};
static_assert(sizeof(GameplayModifiers) == 0xA4);
struct Object_21 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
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
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<HitRecord> hitRecord_4;
    Ref<HitRecord> hitRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    Ref<Object_26> field_0;
    Ref<void> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<Object_33> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x1C];
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x2];
    u8 field_32;
    u8 field_33;
};
static_assert(sizeof(Object_31) == 0x34);
struct Object_32 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    Ref<Object_33> field_0;
    Ref<Object_33> field_4;
    Ref<Object_33> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x29];
    u8 field_3D;
    u8 unknown_3E[0x2];
};
static_assert(sizeof(Object_33) == 0x40);
struct Object_34 {
    Ref<Object_30> field_0;
    Ref<Object_33> field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct FrameTargets {
    Ref<Object_39> table;
    s32 users;
    s32 actualGroupProfile00d5e600;
};
static_assert(sizeof(FrameTargets) == 0xC);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_40) == 0x10);
struct Object_41 {
    u8 unknown_0[0x4];
    Ref<Object_44> field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    Ref<Object_41> field_0;
    Ref<Object_44> field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    Ref<Object_41> field_0;
    Ref<Object_44> field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    Ref<Object_44> field_0;
    Ref<Object_44> field_4;
    Ref<Object_44> field_8;
    u32 field_C;
    u8 unknown_10[0x5];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_44) == 0x18);
struct Object_45 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_45) == 0x10);
struct Object_46 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_46) == 0x4);
#pragma pack(pop)
}
