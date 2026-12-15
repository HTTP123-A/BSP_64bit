// xmenu418540_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu418540 {
#pragma pack(push, 1)
struct Object_1;
struct MovieRecord;
struct Bad_alloc_std;
struct SaveReader;
struct BulletBase;
struct Object_6;
struct Object_7;
struct Object_9;
struct Object_8;
struct ResourceFactoryTree;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_19;
struct Object_18;
struct CommandControllerBase;
struct CommandTarget;
struct Observer;
struct EntityPose;
struct Object_25;
struct Object_24;
struct Exception_std;
struct HudShipScreen45;
struct LuaObject;
struct Unit;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Length_error_std;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct BotTaskGun;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_53;
struct Object_54;
struct Object_55;
struct Object_56;
struct Object_57;
struct Object_58;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct MovieRecord {
    u8 unknown_0[0x58];
    u8 field_58;
    u8 unknown_59[0x3];
    Ref<Object_1> field_5C;
};
static_assert(sizeof(MovieRecord) == 0x60);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct SaveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SaveReader) == 0x4);
struct BulletBase {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    float field_10;
    Ref<SaveReader> saveReader_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u8 unknown_24[0x14];
    u32 field_38;
    u8 unknown_3C[0x8];
    u32 field_44;
    u8 unknown_48[0xC];
    u32 field_54;
    u32 field_58;
    u8 unknown_5C[0x38];
    u32 field_94;
    SaveReader field_98;
    u8 unknown_9C[0x18];
    u32 field_B4;
    u8 unknown_B8[0x18];
    u32 field_D0;
};
static_assert(sizeof(BulletBase) == 0xD4);
struct Object_6 {
    u8 unknown_0[0x3];
    u8 field_3;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    Object_9 field_8;
};
static_assert(sizeof(Object_8) == 0x14);
struct ResourceFactoryTree {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(ResourceFactoryTree) == 0x8);
struct Object_11 {
    Ref<ResourceFactoryTree> resourceFactoryTree_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    Ref<ResourceFactoryTree> resourceFactoryTree_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<Object_13> field_0;
    Ref<Object_15> field_4;
    Ref<Object_13> field_8;
    Ref<Object_15> field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
    Ref<Object_15> field_8;
    u32 field_C;
    u8 unknown_10[0x1];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_19 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Object_19 field_C;
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_18) == 0x1C);
struct CommandControllerBase {
    u8 unknown_0[0x1C];
    u32 field_1C;
    u8 unknown_20[0x14];
    Ref<EntityPose> entityPose_34;
};
static_assert(sizeof(CommandControllerBase) == 0x38);
struct CommandTarget {
    u8 isUnit;
    u8 isPlace;
    u16 unitId;
    Ref<EntityPose> unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct Observer {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x8CC];
    Ref<Object_24> field_9D4;
};
static_assert(sizeof(Observer) == 0x9D8);
struct EntityPose {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x6A];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x6C];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(EntityPose) == 0x178);
struct Object_25 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_24 {
    u8 unknown_0[0x3CC];
    s32 field_3CC;
    Object_25 field_3D0;
};
static_assert(sizeof(Object_24) == 0x3D8);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct HudShipScreen45 {
    u8 unknown_0[0x40];
    Ref<Object_52> field_40;
    float field_44;
    u8 unknown_48[0xC];
    Ref<Object_53> field_54;
    Ref<Object_54> field_58;
    u8 unknown_5C[0xC];
    Ref<Object_55> field_68;
    Ref<Object_56> field_6C;
    Ref<Object_57> field_70;
    Ref<Object_58> field_74;
    Ref<Object_31> field_78;
    Ref<Object_32> field_7C;
    Ref<Object_33> field_80;
    u8 unknown_84[0x80];
    u8 field_104;
    u8 field_105;
    u8 field_106;
    u8 field_107;
    u8 unknown_108[0x20];
    float field_128;
    float field_12C;
    u8 unknown_130[0x54];
    Ref<Unit> unit_184;
};
static_assert(sizeof(HudShipScreen45) == 0x188);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Unit {
    u8 unknown_0[0x538];
    Ref<Object_30> unitClass;
    u8 unknown_53C[0x444];
    float rudderOrder;
};
static_assert(sizeof(Unit) == 0x984);
struct Object_30 {
    u8 unknown_0[0x70];
    s32 field_70;
    u8 unknown_74[0x54];
    s32 field_C8;
};
static_assert(sizeof(Object_30) == 0xCC);
struct Object_31 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_31) == 0x1C);
struct Object_32 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_32) == 0x1C);
struct Object_33 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_33) == 0x1C);
struct Object_34 {
    u8 unknown_0[0x4];
    Ref<Object_35> field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<Object_35> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_39> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct Object_37 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_39> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_38 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    Ref<Object_39> field_0;
    Ref<Object_39> field_4;
    Ref<Object_39> field_8;
    u32 field_C;
    u8 unknown_10[0x9];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_39) == 0x1C);
struct Object_40 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_41) == 0xC);
struct Object_42 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_44) == 0x10);
struct Object_45 {
    Ref<u8> field_0;
};
static_assert(sizeof(Object_45) == 0x4);
struct Object_46 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_46) == 0xC);
struct Object_47 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_47) == 0x8);
struct BotTaskGun {
    float owner00;
    float field_4;
    float field_8;
    u8 unknown_C[0x1C];
    float f28;
    float f2c;
    float f30;
    float f34;
    float f38;
    float f3c;
    float field_40;
    float f44;
    u8 b48;
    u8 b49;
    u8 unknown_4A[0x1];
    u8 b4b;
    float f4c;
    float f50;
    u8 unknown_54[0x20];
    s32 u74;
};
static_assert(sizeof(BotTaskGun) == 0x78);
struct Object_49 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_49) == 0x4);
struct Object_50 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_50) == 0xC);
struct Object_51 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_51) == 0x10);
struct Object_52 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_52) == 0x4);
struct Object_53 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_53) == 0x4);
struct Object_54 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_54) == 0x4);
struct Object_55 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_55) == 0x4);
struct Object_56 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_56) == 0x4);
struct Object_57 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_57) == 0x4);
struct Object_58 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_58) == 0x4);
#pragma pack(pop)
}
