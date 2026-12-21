// xeffects801db0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects801db0e {
#pragma pack(push, 1)
struct RainModel;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct UnitMessage;
struct Object_9;
struct UnitInstance;
struct EffectGroup;
struct CriticalSection;
struct UnitPoseHistoryRing;
struct Vector3f;
struct ShipExplosionFailureTask;
struct TickSubnode;
struct Object_16;
struct EffectHandle;
struct Object_19;
struct Object_20;
struct Object_21;
struct ShipUnit;
struct PointEffect;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct EntityPose;
struct Object_32;
struct Object_33;
struct LiveEffectReferences;
struct SubmarineUnit;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct WarningManager;

struct RainModel {
    s32 object;
    u8 unknown_4[0x184];
    s32 field_188;
    s32 field_18C;
    s32 field_190;
    u8 unknown_194[0x18];
    s32 field_1AC;
    Ref<Object_4> field_1B0;
    s32 field_1B4;
    Ref<Object_5> field_1B8;
    s32 field_1BC;
    Ref<Object_6> field_1C0;
    s32 field_1C4;
    s32 field_1C8;
    u8 unknown_1CC[0x28];
    s32 field_1F4;
};
static_assert(sizeof(RainModel) == 0x1F8);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct UnitMessage {
    s32 table;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 unitId;
    u8 isFromGuest;
    u8 unknown_1B[0x1];
    s32 field_1C;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(UnitMessage) == 0x2C);
struct Object_9 {
    Ref<EffectGroup> effectGroup_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct UnitInstance {
    u8 unknown_0[0x2F0];
    u8 unknown_2F0[0x8];                     // forced visibility and visibility: units::RoleState (own/ships/role_state.h)
    u8 unknown_2F8[0x6D8];
    float field_9D0;
    u8 unknown_9D4[0x14];
    Ref<EffectGroup> effectGroup_9E8;
    Ref<EffectGroup> effectGroup_9EC;
    Ref<EffectGroup> effectGroup_9F0;
    Ref<EffectGroup> effectGroup_9F4;
    u8 unknown_9F8[0x8];
    Ref<EffectGroup> effectGroup_A00;
    Ref<EffectGroup> effectGroup_A04;
    Ref<EffectGroup> effectGroup_A08;
    Ref<EffectGroup> effectGroup_A0C;
    u8 unknown_A10[0x4];
    Ref<s32> field_A14;
    s32 partCount;
    u8 unknown_A1C[0x128];
    Ref<EffectGroup> effectGroup_B44;
    Ref<EffectGroup> effectGroup_B48;
    Ref<EffectGroup> effectGroup_B4C;
    Ref<EffectGroup> effectGroup_B50;
    Object_9 attachSlots;
};
static_assert(sizeof(UnitInstance) == 0xB5C);
struct EffectGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EffectGroup) == 0x4);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct UnitPoseHistoryRing {
    s32 vptr;
    CriticalSection criticalSection;
};
static_assert(sizeof(UnitPoseHistoryRing) == 0x8);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct ShipExplosionFailureTask {
    u32 table;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0x2];
    s32 field_14;
    s32 field_18;
    Vector3f field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    s32 field_30;
    Ref<TickSubnode> tickSubnode_34;
};
static_assert(sizeof(ShipExplosionFailureTask) == 0x38);
struct TickSubnode {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(TickSubnode) == 0x8);
struct Object_16 {
    Ref<TickSubnode> tickSubnode_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct EffectHandle {
    float field_0;
    float field_4;
    s32 field_8;
};
static_assert(sizeof(EffectHandle) == 0xC);
struct Object_19 {
    Ref<PointEffect> pointEffect_0;
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<PointEffect> pointEffect_0;
    u32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    Ref<PointEffect> pointEffect_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct ShipUnit {
    u8 unknown_0[0x9E8];
    Ref<PointEffect> pointEffect_9E8;
    Ref<PointEffect> pointEffect_9EC;
    Ref<PointEffect> pointEffect_9F0;
    Ref<PointEffect> pointEffect_9F4;
    u8 unknown_9F8[0x8];
    Object_19 field_A00;
    u8 unknown_A08[0xC];
    Ref<Ref<PointEffect>> field_A14;
    s32 field_A18;
    u8 unknown_A1C[0x128];
    Object_20 field_B44;
    u8 unknown_B4C[0x8];
    Object_21 field_B54;
    u8 unknown_B5C[0x48];
    Ref<PointEffect> pointEffect_BA4;
    Ref<PointEffect> pointEffect_BA8;
    Ref<PointEffect> pointEffect_BAC;
    Ref<PointEffect> pointEffect_BB0;
    Ref<Object_25> field_BB4;
    Ref<Object_26> field_BB8;
    Ref<Object_24> field_BBC;
    Ref<Object_23> field_BC0;
    u8 unknown_BC4[0x554];
    Ref<Object_27> field_1118;
    s32 field_111C;
};
static_assert(sizeof(ShipUnit) == 0x1120);
struct PointEffect {
    u32 table;
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    u8 items_0[1];
};
static_assert(sizeof(Object_27) == 0x1);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u32 table;
    Ref<Vec3> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_32 {
    u8 unknown_0[0x19EC];
    s32 field_19EC;
};
static_assert(sizeof(Object_32) == 0x19F0);
struct Object_33 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_33) == 0xC);
struct LiveEffectReferences {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LiveEffectReferences) == 0x4);
struct SubmarineUnit {
    u8 unknown_0[0x700];
    float field_700;
    u8 unknown_704[0x4];
    float field_708;
    u8 unknown_70C[0x8F0];
    LiveEffectReferences field_FFC;
    u8 unknown_1000[0x8];
    u8 field_1008;
    u8 unknown_1009[0x3];
};
static_assert(sizeof(SubmarineUnit) == 0x100C);
struct Object_36 {
    u8 unknown_0[0x354];
    Ref<Object_37> field_354;
    u8 unknown_358[0x9C];
    Ref<Object_38> field_3F4;
};
static_assert(sizeof(Object_36) == 0x3F8);
struct Object_37 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_37) == 0x84);
struct Object_38 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_38) == 0x84);
struct Object_39 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_39) == 0xC);
struct Object_40 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
