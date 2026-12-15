// xai9db380e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9db380e {
#pragma pack(push, 1)
struct ShipAiObserverMember;
struct BotStateRegistry;
struct Object_4;
struct Object_5;
struct ShipAiBrain;
struct Object_6;
struct LinkedList;
struct Object_8;
struct ShipAiPathPlan;
struct Object_10;
struct Object_11;
struct Math;
struct ShipAi;
struct Geometry;
struct EntityPose;
struct Vector2f;
struct Object_17;
struct AvoidZoneSegmentList;
struct ShipAiAvoidZoneSearcher;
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
struct ShipAiDebug;
struct DebugDraw;
struct Object_33;
struct Object_34;
struct UnitController;

struct ShipAiObserverMember {
    s32 field_0;
};
static_assert(sizeof(ShipAiObserverMember) == 0x4);
struct BotStateRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct Object_4 {
    s32 field_0;
    u8 unknown_4[0x4];
    ShipAiObserverMember field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    s32 field_0;
    u8 unknown_4[0x4];
    ShipAiObserverMember field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct ShipAiBrain {
    s32 field_0;
    u8 unknown_4[0x4];
    ShipAiObserverMember field_8;
    u8 unknown_C[0x14];
    BotStateRegistry field_20;
    u8 unknown_24[0x10];
    Object_4 field_34;
    u8 unknown_40[0x18];
    Object_5 field_58;
    u8 unknown_64[0x6C];
    s32 field_D0;
    Ref<Object_6> field_D4;
};
static_assert(sizeof(ShipAiBrain) == 0xD8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct LinkedList {
    s32 field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(LinkedList) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct ShipAiPathPlan {
    s32 pathObject244;
    u8 unknown_4[0x18];
    s32 state;
    Ref<Object_10> first;
    s32 current;
    u8 unknown_28[0x8];
    float best;
    s32 value2c4;
    s32 field_38;
};
static_assert(sizeof(ShipAiPathPlan) == 0x3C);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x48];
    s32 field_48;
    u8 unknown_4C[0x64];
    Ref<Object_11> field_B0;
    u8 unknown_B4[0x1C];
    Ref<Object_11> field_D0;
    s32 field_D4;
    u8 field_D8;
    u8 field_D9;
    u8 field_DA;
    u8 unknown_DB[0x1];
    float field_DC;
    s32 field_E0;
    s32 field_E4;
    s32 field_E8;
    s32 field_EC;
    float field_F0;
    u8 unknown_F4[0x4];
    float field_F8;
    float field_FC;
};
static_assert(sizeof(Object_11) == 0x100);
struct Math {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    u8 unknown_10[0x3];
    u8 field_13;
};
static_assert(sizeof(Math) == 0x14);
struct ShipAi {
    u8 unknown_0[0x14];
    Ref<Object_29> deadline158;
    Math deadline15c;
    float sectors;
    float field_30;
    u8 unknown_34[0x10];
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    s32 field_60;
    u8 field_64;
    u8 unknown_65[0x3];
    u8 field_68;
    u8 unknown_69[0x3];
};
static_assert(sizeof(ShipAi) == 0x6C);
struct Geometry {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Geometry) == 0x18);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0x364];
    float field_46C;
    u8 unknown_470[0xBA8];
    Ref<UnitController> unitController_1018;
};
static_assert(sizeof(EntityPose) == 0x101C);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct Object_17 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct AvoidZoneSegmentList {
    Ref<Object_24> field_0;
};
static_assert(sizeof(AvoidZoneSegmentList) == 0x4);
struct ShipAiAvoidZoneSearcher {
    u8 enabled;
    u8 unknown_1[0x17];
    AvoidZoneSegmentList field_18;
};
static_assert(sizeof(ShipAiAvoidZoneSearcher) == 0x1C);
struct Object_20 {
    float field_0;
    float field_4;
    Geometry field_8;
};
static_assert(sizeof(Object_20) == 0x20);
struct Object_21 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    float field_0;
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
};
static_assert(sizeof(Object_23) == 0x14);
struct Object_24 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    Ref<Object_24> field_10;
    u8 unknown_14[0x4];
    Ref<Object_24> field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_24) == 0x20);
struct Object_25 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_28 {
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
};
static_assert(sizeof(Object_28) == 0x28);
struct Object_29 {
    u8 unknown_0[0x5E];
    u8 field_5E;
    u8 unknown_5F[0x1];
};
static_assert(sizeof(Object_29) == 0x60);
struct Object_30 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct ShipAiDebug {
    u8 unknown_0[0x20];
    Ref<ShipAiDebug> shipAiDebug_20;
    u8 unknown_24[0x18];
    Ref<Object_34> field_3C;
    u8 unknown_40[0xC];
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
};
static_assert(sizeof(ShipAiDebug) == 0x68);
struct DebugDraw {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(DebugDraw) == 0xC);
struct Object_33 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_33) == 0x10);
struct Object_34 {
    u8 unknown_0[0x174];
    u8 field_174;
    u8 unknown_175[0x3];
};
static_assert(sizeof(Object_34) == 0x178);
struct UnitController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitController) == 0x4);
#pragma pack(pop)
}
