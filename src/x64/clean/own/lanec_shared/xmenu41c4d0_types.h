// xmenu41c4d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu41c4d0 {
#pragma pack(push, 1)
struct BulletClass;
struct Object_3;
struct BulletClassCache;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct MissionEntity;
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
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct AutoTarget;
struct WeaponDirector;
struct Object_30;
struct Object_31;
struct Object_32;
struct Bad_alloc_std;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct RefPtrRange;
struct Object_41;
struct Object_42;
struct Object_43;
struct DynShapeDescVector;
struct Object_45;
struct Object_46;
struct Object_47;
struct BotStateRegistry;
struct Object_50;
struct ShipAiSubAttack;

struct BulletClass {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    String field_10;
    String field_18;
    u8 unknown_20[0x4];
    Ref<Object_21> field_24;
    Ref<Object_20> field_28;
    Ref<Object_19> field_2C;
    Ref<Object_18> field_30;
    Ref<Object_17> field_34;
    Ref<Object_16> field_38;
    Ref<Object_15> field_3C;
    Ref<Object_14> field_40;
    Ref<Object_13> field_44;
    Ref<Object_12> field_48;
    u8 unknown_4C[0x2C];
    Ref<Object_10> field_78;
    Ref<Object_11> field_7C;
    u8 unknown_80[0x20];
    String field_A0;
    Ref<Object_6> field_A8;
};
static_assert(sizeof(BulletClass) == 0xAC);
struct Object_3 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct BulletClassCache {
    s32 field_0;
};
static_assert(sizeof(BulletClassCache) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x19CC];
    Ref<Object_8> field_19CC;
};
static_assert(sizeof(Object_7) == 0x19D0);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Ref<MissionEntity>> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct MissionEntity {
    u8 unknown_0[0x38];
    Ref<MissionEntity> missionEntity_38;
    u8 unknown_3C[0x138];
    Ref<BulletClass> bulletClass_174;
    u8 unknown_178[0x19C];
    Ref<BulletClass> bulletClass_314;
};
static_assert(sizeof(MissionEntity) == 0x318);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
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
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xC];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_22) == 0x1C);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x48];
    u32 field_48;
};
static_assert(sizeof(Object_25) == 0x4C);
struct Object_26 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_26) == 0x1C);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct AutoTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTarget) == 0x4);
struct WeaponDirector {
    s32 table;
    Ref<Object_30> subKind2Value;
    s32 field_8;
    Ref<Object_30> fireTarget;
    AutoTarget targetChangeGate;
    u8 unknown_14[0x20];
    float field_34;
    float field_38;
    float firesFreely;
};
static_assert(sizeof(WeaponDirector) == 0x40);
struct Object_30 {
    u8 unknown_0[0x24C];
    s32 field_24C;
};
static_assert(sizeof(Object_30) == 0x250);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    Ref<Object_25> field_8;
    Ref<Object_25> field_C;
};
static_assert(sizeof(Object_32) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    Ref<Object_35> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct Object_38 {
    Ref<Object_39> field_0;
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct RefPtrRange {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RefPtrRange) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
    Ref<RefPtrRange> refPtrRange_4;
    Ref<RefPtrRange> refPtrRange_8;
    s32 field_C;
};
static_assert(sizeof(Object_41) == 0x10);
struct Object_42 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct DynShapeDescVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(DynShapeDescVector) == 0xC);
struct Object_45 {
    Ref<DynShapeDescVector> dynShapeDescVector_0;
    s32 field_4;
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
};
static_assert(sizeof(Object_45) == 0x48);
struct Object_46 {
    Ref<DynShapeDescVector> dynShapeDescVector_0;
    s32 field_4;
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
};
static_assert(sizeof(Object_46) == 0x48);
struct Object_47 {
    float field_0;
    float field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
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
};
static_assert(sizeof(Object_47) == 0x48);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct Object_50 {
    u32 table;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    s32 field_1C;
};
static_assert(sizeof(Object_50) == 0x20);
struct ShipAiSubAttack {
    s32 intervalC8;
    s32 countdownCc;
    s32 seeded;
    s32 approach;
    s32 field_10;
    s32 fire;
    u8 field_18;
    u8 unknown_19[0x3];
    s32 field_1C;
    BotStateRegistry field_20;
    u8 unknown_24[0x10];
    Object_50 field_34;
    u8 unknown_54[0x4];
    Object_50 field_58;
    u8 unknown_78[0x50];
    float field_C8;
    float field_CC;
    s32 field_D0;
    Ref<Object_50> field_D4;
};
static_assert(sizeof(ShipAiSubAttack) == 0xD8);
#pragma pack(pop)
}
