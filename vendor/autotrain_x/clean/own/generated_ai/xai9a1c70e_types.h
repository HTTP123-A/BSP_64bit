// xai9a1c70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9a1c70e {
#pragma pack(push, 1)
struct ObservedOwnerBase;
struct BotApproachCloseToShip;
struct PointObserverElement;
struct Observer;
struct Object_5;
struct Object_6;
struct PilotBot;
struct BotStateCloseToShipStayClose;
struct BotStateRegistry;
struct BotStateMoveTo;
struct BotStateFollow;
struct Object_13;
struct BotTaskCloseToShip;
struct Geometry;
struct EntityPose;
struct Vector2f;
struct Object_17;
struct Object_18;
struct Object_19;
struct Unit;
struct PilotControl;
struct PlaneClass;

struct ObservedOwnerBase {
    s32 field_0;
};
static_assert(sizeof(ObservedOwnerBase) == 0x4);
struct BotApproachCloseToShip {
    s32 field_0;
    u8 unknown_4[0x8];
    Ref<Object_6> field_C;
    u8 unknown_10[0x14];
    float field_24;
    u8 unknown_28[0x4];
    ObservedOwnerBase field_2C;
    u8 unknown_30[0x14];
    u8 field_44;
    u8 unknown_45[0x3];
    float field_48;
    float field_4C;
};
static_assert(sizeof(BotApproachCloseToShip) == 0x50);
struct PointObserverElement {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
};
static_assert(sizeof(PointObserverElement) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_5 {
    u8 unknown_0[0x42C];
    s32 field_42C;
};
static_assert(sizeof(Object_5) == 0x430);
struct Object_6 {
    u8 unknown_0[0x398];
    float field_398;
};
static_assert(sizeof(Object_6) == 0x39C);
struct PilotBot {
    Ref<BotTaskCloseToShip> botTaskCloseToShip_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotStateCloseToShipStayClose {
    s32 field_0;
    PilotBot field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(BotStateCloseToShipStayClose) == 0x20);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateMoveTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateMoveTo) == 0x4);
struct BotStateFollow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateFollow) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct BotTaskCloseToShip {
    s32 field_0;
    Ref<EntityPose> entityPose_4;
    Ref<PlaneClass> planeClass_8;
    s32 field_C;
    u8 unknown_10[0x8];
    Ref<Object_17> field_18;
    u8 unknown_1C[0x24];
    Ref<EntityPose> entityPose_40;
    u8 field_44;
    u8 unknown_45[0x3];
    float field_48;
    s32 field_4C;
    BotStateRegistry field_50;
    u8 unknown_54[0x10];
    BotStateMoveTo field_64;
    u8 unknown_68[0x38];
    BotStateFollow field_A0;
    u8 unknown_A4[0x94];
    u8 items_138[29];
    u8 unknown_155[0x1BB];
    Ref<Object_13> field_310;
    u8 unknown_314[0xE8];
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x4];
    Ref<PilotControl> pilotControl_404;
    u8 unknown_408[0x34];
    u8 field_43C;
    u8 unknown_43D[0xB];
    s32 field_448;
    u8 unknown_44C[0x10];
    Object_13 field_45C;
    u8 unknown_460[0x38];
    Object_13 field_498;
    u8 unknown_49C[0xB4];
    float field_550;
};
static_assert(sizeof(BotTaskCloseToShip) == 0x554);
struct Geometry {
    float field_0;
    float field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Vector2f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector2f) == 0x10);
struct Object_17 {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0xC];
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    u8 unknown_2D0[0x8];
    s32 field_2D8;
};
static_assert(sizeof(Object_17) == 0x2DC);
struct Object_18 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_19) == 0x54);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct PilotControl {
    u8 unknown_0[0x370];
    s32 field_370;
};
static_assert(sizeof(PilotControl) == 0x374);
struct PlaneClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneClass) == 0x4);
#pragma pack(pop)
}
