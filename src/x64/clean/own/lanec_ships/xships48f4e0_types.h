// xships48f4e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships48f4e0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct ShipSystems;
struct Object_5;
struct Object_6;
struct Object_7;
struct ShipGlobals;
struct Object_9;
struct Object_10;
struct MBombPlatform;
struct GunFireMessage;
struct Plane;
struct BombProjectile;
struct Session;
struct Object_16;
struct Object_17;
struct Object_18;
struct Bad_alloc_std;
struct Exception_std;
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
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct GunClass;
struct LuaObject;
struct EffectHandle;
struct Object_39;
struct Object_40;
struct GunRecordArray;
struct GunDescriptor;
struct HudMapIconArray;
struct Object_44;
struct CloudInstance;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_53;
struct UnitTickableEntity;
struct MissionScoring;
struct Object_56;
struct WarningManager;

struct Object_1 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    Ref<Object_1> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct ShipSystems {
    Ref<UnitTickableEntity> unitTickableEntity_0;
    u8 unknown_4[0x10];
    Object_1 field_14;
    u8 unknown_20[0x24];
    u8 field_44;
    u8 unknown_45[0x3];
};
static_assert(sizeof(ShipSystems) == 0x48);
struct Object_5 {
    u8 unknown_0[0x30];
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(Object_5) == 0x38);
struct Object_6 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1B8];
    Ref<MissionScoring> missionScoring_21A0;
};
static_assert(sizeof(Object_6) == 0x21A4);
struct Object_7 {
    u8 unknown_0[0x28];
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_7) == 0x30);
struct ShipGlobals {
    u8 unknown_0[0x3DC];
    float field_3DC;
    float field_3E0;
};
static_assert(sizeof(ShipGlobals) == 0x3E4);
struct Object_9 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct MBombPlatform {
    u8 unknown_0[0x7C];
    s32 field_7C;
    u8 unknown_80[0x28];
    u8 field_A8;
    u8 unknown_A9[0x37];
    Ref<Plane> plane_E0;
    Ref<Object_18> field_E4;
    Ref<Object_17> field_E8;
    u8 unknown_EC[0x88];
    s32 field_174;
    u8 unknown_178[0xC];
    float field_184;
    u8 field_188;
    u8 unknown_189[0x3];
};
static_assert(sizeof(MBombPlatform) == 0x18C);
struct GunFireMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GunFireMessage) == 0x4);
struct Plane {
    u8 unknown_0[0x5C];
    u8 inWorld;
    u8 dead;
    u8 removed;
    u8 unknown_5F[0x1];
    u8 dying;
    u8 unknown_61[0x4D7];
    s32 field_538;
};
static_assert(sizeof(Plane) == 0x53C);
struct BombProjectile {
    u8 unknown_0[0x44];
    Ref<BombProjectile> bombProjectile_44;
};
static_assert(sizeof(BombProjectile) == 0x48);
struct Session {
    Ref<Object_56> mode;
};
static_assert(sizeof(Session) == 0x4);
struct Object_16 {
    u8 unknown_0[0xE];
    u8 field_E;
    u8 unknown_F[0x1];
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_17) == 0x38);
struct Object_18 {
    u8 unknown_0[0xE0];
    float field_E0;
};
static_assert(sizeof(Object_18) == 0xE4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_21 {
    Ref<Object_24> field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_21) == 0x14);
struct Object_22 {
    Ref<Object_24> field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x10];
    u32 field_10;
};
static_assert(sizeof(Object_23) == 0x14);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<Object_29> field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_25) == 0x14);
struct Object_26 {
    Ref<Object_29> field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_26) == 0x14);
struct Object_27 {
    float field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_27) == 0x14);
struct Object_28 {
    float field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_28) == 0x14);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_30) == 0x10);
struct Object_31 {
    Ref<Object_33> field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_31) == 0x10);
struct Object_32 {
    Ref<Object_33> field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
    Ref<Object_30> field_14;
};
static_assert(sizeof(Object_32) == 0x18);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_34) == 0x1C);
struct Object_35 {
    s32 field_0;
    Ref<u32> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct GunClass {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    Ref<Object_39> field_C;
    Ref<Object_39> field_10;
    Ref<Object_39> field_14;
    Ref<Object_39> field_18;
    float field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    Ref<Object_40> field_34;
};
static_assert(sizeof(GunClass) == 0x38);
struct LuaObject {
    u8 unknown_0[0x4];
    u32 kind;
};
static_assert(sizeof(LuaObject) == 0x8);
struct EffectHandle {
    s32 field_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct GunRecordArray {
    s32 field_0;
};
static_assert(sizeof(GunRecordArray) == 0x4);
struct GunDescriptor {
    u8 unknown_0[0x74];
    GunRecordArray field_74;
    s32 field_78;
    u8 unknown_7C[0x4];
    s32 field_80;
    u8 field_84;
    u8 field_85;
    u8 unknown_86[0x2];
    float field_88;
    float field_8C;
    float field_90;
    u8 field_94;
    u8 field_95;
    u8 unknown_96[0x12];
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    u8 unknown_B8[0x10];
    s32 field_C8;
    s32 field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
};
static_assert(sizeof(GunDescriptor) == 0xDC);
struct HudMapIconArray {
    Ref<Object_44> field_0;
};
static_assert(sizeof(HudMapIconArray) == 0x4);
struct Object_44 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_44) == 0xC);
struct CloudInstance {
    u8 unknown_0[0x1D8];
    float field_1D8;
};
static_assert(sizeof(CloudInstance) == 0x1DC);
struct Object_46 {
    u8 unknown_0[0x4];
    Ref<Object_47> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_46) == 0xC);
struct Object_47 {
    Ref<Object_47> field_0;
    Ref<Object_47> field_4;
    s32 field_8;
    u8 unknown_C[0x1C];
    String field_28;
};
static_assert(sizeof(Object_47) == 0x30);
struct Object_48 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_48) == 0x1C);
struct Object_49 {
    u8 unknown_0[0x4];
    Ref<Object_50> field_4;
};
static_assert(sizeof(Object_49) == 0x8);
struct Object_50 {
    Ref<Object_50> field_0;
    Ref<Object_50> field_4;
    Ref<Object_50> field_8;
    u8 unknown_C[0x8D];
    u8 field_99;
    u8 unknown_9A[0x2];
};
static_assert(sizeof(Object_50) == 0x9C);
struct Object_51 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_51) == 0x8);
struct Object_52 {
    Ref<Object_52> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    String field_C;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x1];
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_52) == 0x28);
struct Object_53 {
    Ref<Object_53> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    String field_C;
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0x1];
    u8 field_29;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(Object_53) == 0x2C);
struct UnitTickableEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitTickableEntity) == 0x4);
struct MissionScoring {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionScoring) == 0x4);
struct Object_56 {
    u8 unknown_0[0x1D0];
    s32 field_1D0;
    u8 unknown_1D4[0x30];
    s32 field_204;
};
static_assert(sizeof(Object_56) == 0x208);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
