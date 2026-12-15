// xscene488630_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene488630 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Unknown;
struct Object_11;
struct Object_13;
struct Object_12;
struct Object_14;
struct Object_16;
struct LayeredEntity;
struct Object_17;
struct Matrix;
struct Object_18;
struct Object_20;
struct Game;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct CharacterString;
struct Logic_error_std;
struct Object_29;
struct ShipIdleActor;
struct Soldier;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Length_error_std;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Bad_alloc_std;
struct Object_48;
struct Record4C;
struct Object_50;
struct ShipIdleActors;
struct Object_52;
struct Vector4f;
struct EntityPose;
struct Object_55;
struct Object_56;
struct Object_57;
struct Object_58;
struct Object_59;
struct MissionEntity;
struct Object_61;
struct Object_62;
struct Object_63;
struct Object_65;
struct Object_64;
struct Object_66;
struct Object_67;
struct Object_68;
struct Party;
struct GameWorld;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    Ref<Object_1> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_1> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u32 field_C;
    u8 unknown_10[0x5];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_6 {
    u8 unknown_0[0x18];
    u32 field_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct Object_7 {
    Ref<Object_12> field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    u8 unknown_0[0x8];
    Ref<u32> field_8;
    u8 unknown_C[0x8];
    u32 field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Unknown {
    s32 vtable;
    u8 unknown_4[0x14];
    float field_18;
    u8 unknown_1C[0x1C];
    s32 field_38;
    u8 unknown_3C[0x30];
    Object_6 field_6C;
    u8 unknown_88[0x30];
    Object_7 field_B8;
    u8 unknown_C8[0x10];
    Ref<Ref<Object_12>> field_D8;
    u8 unknown_DC[0xA0];
    Object_8 field_17C;
    u8 unknown_184[0x8];
    u32 field_18C;
    u8 unknown_190[0x3C];
    Object_9 field_1CC;
    u8 unknown_1E0[0x2C];
    u8 items_20C[4];
    Object_10 field_210;
};
static_assert(sizeof(Unknown) == 0x228);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Ref<Object_12>> field_4;
    Ref<Object_14> field_8;
    Ref<Object_11> field_C;
    u8 unknown_10[0x8];
    Ref<Object_13> field_18;
    u8 unknown_1C[0x1C8];
    Object_13 field_1E4;
};
static_assert(sizeof(Object_12) == 0x1E8);
struct Object_14 {
    u8 unknown_0[0x38];
    u8 field_38;
    u8 unknown_39[0x3];
};
static_assert(sizeof(Object_14) == 0x3C);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_18>> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct LayeredEntity {
    u8 items_0[4];
    u8 unknown_4[0x1C];
    Ref<Object_68> items_20[91];
    u8 items_18C[1];
    u8 unknown_18D[0x3];
};
static_assert(sizeof(LayeredEntity) == 0x190);
struct Object_17 {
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
    float field_40;
    float field_44;
    float field_48;
};
static_assert(sizeof(Object_17) == 0x4C);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_18 {
    u8 unknown_0[0x74];
    Matrix field_74;
    u8 unknown_78[0x2C];
    float field_A4;
    float field_A8;
    float field_AC;
};
static_assert(sizeof(Object_18) == 0xB0);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Party> party_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Game {
    u8 unknown_0[0x19CC];
    s32 world;
    u8 unknown_19D0[0x20];
    Ref<GameWorld> sea;
    u8 unknown_19F4[0x8];
    Ref<Object_56> camera;
    u8 unknown_1A00[0x4D4];
    Ref<EntityPose> entityPose_1ED4;
};
static_assert(sizeof(Game) == 0x1ED8);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_25) == 0x1C);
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
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct ShipIdleActor {
    u8 unknown_0[0x20];
    Ref<Object_33> field_20;
    u8 unknown_24[0x4];
    u32 field_28;
    u8 unknown_2C[0x18];
    Ref<Object_32> field_44;
    u8 unknown_48[0xC];
    Ref<Object_32> field_54;
    u8 unknown_58[0xC];
    s32 field_64;
    u8 unknown_68[0xC];
    s32 field_74;
};
static_assert(sizeof(ShipIdleActor) == 0x78);
struct Soldier {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Soldier) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0x504];
    s32 field_538;
};
static_assert(sizeof(Object_33) == 0x53C);
struct Object_34 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    Ref<Object_10> field_0;
    Ref<u32> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_36 {
    Ref<Object_10> field_0;
    Ref<u32> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_37 {
    Ref<Object_10> field_0;
    Ref<u32> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_38 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_38) == 0x10);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_42> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_40 {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_40) == 0xC);
struct Object_41 {
    u8 field_0;
};
static_assert(sizeof(Object_41) == 0x1);
struct Object_42 {
    Ref<Object_42> field_0;
    Ref<Object_42> field_4;
    Ref<Object_42> field_8;
    u32 field_C;
    float field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
    s32 field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    s32 field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
};
static_assert(sizeof(Object_42) == 0x48);
struct Object_43 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    u8 unknown_0[0x4];
    Ref<Object_45> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_44) == 0x10);
struct Object_45 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_45) == 0x18);
struct Object_46 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_46) == 0x18);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_48 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_48) == 0x10);
struct Record4C {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Record4C) == 0x4);
struct Object_50 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_50) == 0x10);
struct ShipIdleActors {
    u8 unknown_0[0x20];
    Ref<Object_55> field_20;
    s32 field_24;
    u8 unknown_28[0x4C];
    s32 field_74;
    s32 field_78;
    u8 unknown_7C[0x4];
    u32 field_80;
    u8 unknown_84[0x10];
    u8 field_94;
    u8 unknown_95[0x3];
};
static_assert(sizeof(ShipIdleActors) == 0x98);
struct Object_52 {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_52) == 0x1C);
struct Vector4f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector4f) == 0x10);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_55 {
    u8 unknown_0[0x74];
    u32 field_74;
    u8 unknown_78[0x4C0];
    s32 field_538;
};
static_assert(sizeof(Object_55) == 0x53C);
struct Object_56 {
    u8 unknown_0[0x4];
    Ref<Object_58> field_4;
    u8 unknown_8[0x1BC];
    float field_1C4;
};
static_assert(sizeof(Object_56) == 0x1C8);
struct Object_57 {
    u8 unknown_0[0x4];
    Ref<u32> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_57) == 0xC);
struct Object_58 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_58) == 0x4);
struct Object_59 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_59) == 0x10);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
struct Object_61 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_61>> field_4;
};
static_assert(sizeof(Object_61) == 0x8);
struct Object_62 {
    Ref<Object_42> field_0;
    u32 field_4;
    float field_8;
    float field_C;
    s32 field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    s32 field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_62) == 0x40);
struct Object_63 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_63) == 0x10);
struct Object_65 {
    Ref<Object_29> field_0;
};
static_assert(sizeof(Object_65) == 0x4);
struct Object_64 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_65 field_10;
    Ref<Object_67> field_14;
};
static_assert(sizeof(Object_64) == 0x18);
struct Object_66 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_64> field_10;
    Ref<Object_64> field_14;
    Ref<Object_64> field_18;
    Ref<Object_63> field_1C;
};
static_assert(sizeof(Object_66) == 0x20);
struct Object_67 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
    Ref<Object_29> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_67) == 0x10);
struct Object_68 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_68) == 0x4);
struct Party {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Party) == 0x4);
struct GameWorld {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameWorld) == 0x4);
#pragma pack(pop)
}
