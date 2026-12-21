// xai70ecf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai70ecf0e {
#pragma pack(push, 1)
struct Object_2;
struct UnitGroup;
struct Matrix;
struct Vector3f;
struct EntityPose;
struct Geometry;
struct Object_6;
struct Observer;
struct GameUnitMessage;
struct Object_10;
struct TurningGunBase;
struct Gun;
struct Object_13;
struct Object_14;
struct CallbackOwner;
struct TickSubnodeOwner;
struct GunBot;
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
struct Object_28;

struct Object_2 {
    Ref<Observer> observer_0;
    u8 unknown_4[0x30];
    u32 field_34;
};
static_assert(sizeof(Object_2) == 0x38);
struct UnitGroup {
    u8 unknown_0[0x14];
    Ref<EntityPose> entityPose_14;
    Object_2 field_18;
    u8 unknown_50[0x4A8];
    s32 memberCount;
};
static_assert(sizeof(UnitGroup) == 0x4FC);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 unknown_D0[0x2C];
    Vector3f field_FC;
    u8 unknown_100[0xC];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
    u8 unknown_114[0x310];
    float field_424;
    u8 unknown_428[0x4];
    float field_42C;
};
static_assert(sizeof(EntityPose) == 0x430);
struct Geometry {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Geometry) == 0xC);
struct Object_6 {
    Ref<EntityPose> entityPose_0;
    Geometry field_4;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_6) == 0x30);
struct Observer {
    u8 unknown_0[0x284];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
};
static_assert(sizeof(Observer) == 0x288);
struct GameUnitMessage {
    u8 unknown_0[0x24];
    u16 field_24;
    u16 field_26;
    s32 field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(GameUnitMessage) == 0x3C);
struct Object_10 {
    u16 field_0;
    u16 field_2;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct TurningGunBase {
    u8 unknown_0[0x390];
    Ref<Object_18> field_390;
    Ref<Object_19> field_394;
    Ref<Object_20> field_398;
    Ref<Object_21> field_39C;
    Ref<Object_22> field_3A0;
    Ref<Object_23> field_3A4;
};
static_assert(sizeof(TurningGunBase) == 0x3A8);
struct Gun {
    u8 unknown_0[0x390];
    Ref<Object_24> botSlot1;
    Ref<Object_25> botSlot16;
    Ref<Object_14> botSlot4;
    Ref<Object_26> torpedoTarget;
    Ref<Object_27> field_3A0;
    Ref<Object_28> field_3A4;
};
static_assert(sizeof(Gun) == 0x3A8);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct TickSubnodeOwner {
    u8 unknown_0[0x1C];
    CallbackOwner field_1C;
};
static_assert(sizeof(TickSubnodeOwner) == 0x20);
struct GunBot {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(GunBot) == 0x38);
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
};
static_assert(sizeof(Object_22) == 0x4);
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
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
