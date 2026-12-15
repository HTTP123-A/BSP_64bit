// xscene71fde0y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene71fde0y {
#pragma pack(push, 1)
struct Point3Vector;
struct DirectorPathObject;
struct SessionMessage;
struct Object_3;
struct Object_5;
struct Object_6;
struct EntityPose;
struct Object_8;
struct Game;
struct UnitInstance;
struct Session;
struct GunShotDecision;
struct Object_13;
struct SpatialIndex;
struct Object_15;

struct Point3Vector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Point3Vector) == 0xC);
struct DirectorPathObject {
    u8 unknown_0[0x4];
    Ref<Object_6> followMode08;
    u8 unknown_8[0x38];
    Point3Vector field_40;
};
static_assert(sizeof(DirectorPathObject) == 0x4C);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    SessionMessage field_18;
    s32 field_1C;
    u8 unknown_20[0x10];
    u16 field_30;
    u8 field_32;
    u8 unknown_33[0x1];
    u8 field_34;
    u8 unknown_35[0x3];
};
static_assert(sizeof(Object_3) == 0x38);
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x34];
    Ref<EntityPose> entityPose_34;
    u8 unknown_38[0x16C];
    s32 items_1A4[1];
};
static_assert(sizeof(Object_6) == 0x1A8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_8 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Game {
    u8 unknown_0[0x1FE4];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct GunShotDecision {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(GunShotDecision) == 0x8);
struct Object_13 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_13) == 0x58);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct Object_15 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_15) == 0x58);
#pragma pack(pop)
}
