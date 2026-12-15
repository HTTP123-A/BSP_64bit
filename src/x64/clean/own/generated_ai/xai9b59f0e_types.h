// xai9b59f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9b59f0e {
#pragma pack(push, 1)
struct FollowObserverMember;
struct Math;
struct BotApproachLevelBomb;
struct Unit;
struct CallbackOwner;
struct BotStateRegistry;
struct LandMoveToState;
struct LandSharedState;
struct BotTaskLevelBomb;
struct PlaneSquadron;
struct PlaneClass;
struct Geometry;
struct Vector2f;
struct EntityPose;
struct BotStateLevelBombMoveTo;
struct BotStateLevelBombRun;
struct ArchiveReaderRef;
struct Object_18;
struct Object_19;
struct Object_20;

struct FollowObserverMember {
    s32 field_0;
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct BotApproachLevelBomb {
    u8 unknown_0[0x4];
    Ref<BotApproachLevelBomb> rounds2c;
    Ref<PlaneClass> projtime74;
    Ref<PlaneSquadron> fallTimeA4;
    u8 unknown_10[0x8];
    FollowObserverMember dropAltB0;
    float attackDistB4;
    float inRangeB8;
    u8 unknown_24[0x8];
    s32 timeErrorC4;
    u8 unknown_30[0x5C];
    float field_8C;
    u8 unknown_90[0x8];
    Math field_98;
    float field_9C;
    u8 field_A0;
    u8 unknown_A1[0xB];
    float field_AC;
    u8 unknown_B0[0x4];
    float field_B4;
    u8 unknown_B8[0x10];
    s32 field_C8;
    u8 field_CC;
    u8 unknown_CD[0x3];
    float field_D0;
    u8 unknown_D4[0x4];
    float field_D8;
    u8 unknown_DC[0xB88];
    float field_C64;
};
static_assert(sizeof(BotApproachLevelBomb) == 0xC68);
struct Unit {
    u8 unknown_0[0x290];
    float field_290;
    u8 field_294;
    u8 unknown_295[0x7];
    float field_29C;
    u8 field_2A0;
    u8 unknown_2A1[0xF];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x4];
    float field_2BC;
    u8 unknown_2C0[0x4];
    float lastHit;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
    u8 unknown_2DC[0x949];
    u8 field_C25;
    u8 unknown_C26[0x3E];
    float field_C64;
    float field_C68;
};
static_assert(sizeof(Unit) == 0xC6C);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct LandMoveToState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandMoveToState) == 0x4);
struct LandSharedState {
    s32 field_0;
    Ref<BotTaskLevelBomb> botTaskLevelBomb_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    FollowObserverMember field_18;
    u8 unknown_1C[0x7C];
    float field_98;
    u8 unknown_9C[0x4];
    u8 field_A0;
    u8 unknown_A1[0x3];
};
static_assert(sizeof(LandSharedState) == 0xA4);
struct BotTaskLevelBomb {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_20> field_8;
    u8 unknown_C[0x24];
    CallbackOwner field_30;
    u8 unknown_34[0xA8];
    BotStateRegistry field_DC;
    u8 unknown_E0[0x10];
    LandMoveToState field_F0;
    u8 unknown_F4[0x48];
    u8 items_13C[161];
    u8 unknown_1DD[0x1F];
    u8 items_1FC[161];
    u8 unknown_29D[0x1F];
    u8 items_2BC[161];
    u8 unknown_35D[0x3];
};
static_assert(sizeof(BotTaskLevelBomb) == 0x360);
struct PlaneSquadron {
    u8 unknown_0[0x3D0];
    Ref<EntityPose> carrier;
    u8 unknown_3D4[0x10];
    s32 field_3E4;
};
static_assert(sizeof(PlaneSquadron) == 0x3E8);
struct PlaneClass {
    u8 unknown_0[0x188];
    float topSpeed;
};
static_assert(sizeof(PlaneClass) == 0x18C);
struct Geometry {
    float field_0;
};
static_assert(sizeof(Geometry) == 0x4);
struct Vector2f {
    float field_0;
    float field_4;
    float field_8;
    Geometry field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Vector2f) == 0x1C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct BotStateLevelBombMoveTo {
    s32 field_0;
    u8 unknown_4[0x14];
    s32 field_18;
    u8 unknown_1C[0x20];
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
};
static_assert(sizeof(BotStateLevelBombMoveTo) == 0x4C);
struct BotStateLevelBombRun {
    s32 field_0;
    u8 unknown_4[0x14];
    s32 field_18;
    u8 unknown_1C[0x20];
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
};
static_assert(sizeof(BotStateLevelBombRun) == 0x4C);
struct ArchiveReaderRef {
    s32 field_0;
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(ArchiveReaderRef) == 0xC);
struct Object_18 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_18) == 0x54);
struct Object_19 {
    s32 field_0;
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x268];
    float field_268;
};
static_assert(sizeof(Object_20) == 0x26C);
#pragma pack(pop)
}
