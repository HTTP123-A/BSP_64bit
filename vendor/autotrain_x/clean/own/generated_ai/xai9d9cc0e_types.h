// xai9d9cc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9d9cc0e {
#pragma pack(push, 1)
struct ShipAiPathPlan;
struct AvoidZoneSegmentList;
struct ShipAiAvoidZoneSearcher;
struct ShipAi;
struct Object_5;
struct Object_6;
struct ObservedOwnerBase;
struct ShipAiPathNode;
struct Object_9;
struct DebugDraw;
struct EntityPose;
struct Object_12;
struct Object_13;
struct Object_14;
struct UnitInstance;
struct WeaponDirector;

struct ShipAiPathPlan {
    s32 pathObject244;
    float roomLeft;
    float roomRight;
    float count248;
    float index258;
    float value250;
    float limit254;
    s32 state;
    s32 first;
    s32 current;
    u8 unknown_28[0x4];
    float slack;
    float best;
    s32 value2c4;
    s32 field_38;
    s32 field_3C;
    u8 unknown_40[0x8];
    s32 field_48;
};
static_assert(sizeof(ShipAiPathPlan) == 0x4C);
struct AvoidZoneSegmentList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZoneSegmentList) == 0x4);
struct ShipAiAvoidZoneSearcher {
    u8 enabled;
    u8 unknown_1[0x13];
    s32 layerKey;
    AvoidZoneSegmentList field_18;
};
static_assert(sizeof(ShipAiAvoidZoneSearcher) == 0x1C);
struct ShipAi {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    u8 navigation;
    u8 unknown_9[0xF];
    u32 deadline15c;
    u8 unknown_1C[0x14C];
    s32 field_168;
    u8 unknown_16C[0x18];
    float field_184;
    float field_188;
    u8 unknown_18C[0x23C];
    float field_3C8;
    u8 unknown_3CC[0x28];
    u8 field_3F4;
    u8 unknown_3F5[0x7];
    Ref<UnitInstance> unitInstance_3FC;
    u8 unknown_400[0x624];
    ShipAiAvoidZoneSearcher field_A24;
    u8 unknown_A40[0x4];
    u8 field_A44;
    u8 unknown_A45[0x13];
    s32 field_A58;
    AvoidZoneSegmentList field_A5C;
    u8 unknown_A60[0x4];
    u8 field_A64;
    u8 unknown_A65[0x13];
    s32 field_A78;
    AvoidZoneSegmentList field_A7C;
};
static_assert(sizeof(ShipAi) == 0xA80);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    u8 unknown_0[0x242];
    u8 field_242;
    u8 unknown_243[0x1];
};
static_assert(sizeof(Object_6) == 0x244);
struct ObservedOwnerBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObservedOwnerBase) == 0x4);
struct ShipAiPathNode {
    u8 unknown_0[0x4C];
    ObservedOwnerBase nextPenalty;
};
static_assert(sizeof(ShipAiPathNode) == 0x50);
struct Object_9 {
    u8 unknown_0[0xAA8];
    Ref<EntityPose> entityPose_AA8;
    u8 unknown_AAC[0xC];
    Ref<WeaponDirector> weaponDirector_AB8;
};
static_assert(sizeof(Object_9) == 0xABC);
struct DebugDraw {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(DebugDraw) == 0x8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    DebugDraw field_FC;
};
static_assert(sizeof(EntityPose) == 0x104);
struct Object_12 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
#pragma pack(pop)
}
