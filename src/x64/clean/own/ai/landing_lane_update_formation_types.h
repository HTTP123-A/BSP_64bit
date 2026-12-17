#pragma once
#include "../auto/auto_support.h"

namespace game::ai_landing_lane_update_formation {
#pragma pack(push, 1)
struct SoldierNode;
struct IndexNode;
struct Soldier;
struct SceneNode;
struct Prototype;
struct PathEntity;
struct CameraPath;
struct Landscape;
struct Game;
struct LandingLane;
struct Matrix {
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 forward;
    float w2;
    Vec3 place;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct Box {
    Vec3 low, high;
};
static_assert(sizeof(Box) == 0x18);
struct SoldierNode {
    Ref<SoldierNode> next, previous;
    Ref<Soldier> soldier;
};
struct IndexNode {
    Ref<IndexNode> next, previous;
    s32 index;
};
struct SoldierList {
    u8 unknown_0[4];
    Ref<SoldierNode> end;
};
struct IndexList {
    u8 unknown_0[4];
    Ref<IndexNode> end;
};
struct WeightedIndex {
    u8 unknown_0[4];
};
struct Animation {
    u8 unknown_0[8];
};
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> parent;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Soldier {
    u8 unknown_0[0x48];
    Ref<SceneNode> scene;
    u8 unknown_4C[0x10];
    u8 shown;
    u8 unknown_5D[0x17];
    Matrix world;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(Soldier) == 0x110);
struct Prototype {
    u32 vtable;
};
static_assert(sizeof(Prototype) == 0x4);
struct PathEntity {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0x8];
    s32 field_3C;
};
static_assert(sizeof(PathEntity) == 0x40);
struct CameraPath {
    u32 vtable;
};
static_assert(sizeof(CameraPath) == 0x4);
struct Landscape {
    u8 unknown_0[0xA8];
    float waterDepth;
};
static_assert(sizeof(Landscape) == 0xAC);
struct Game {
    u32 field_0;
};
static_assert(sizeof(Game) == 0x4);
struct LandingLane {
    u8 unknown_0[0x20];
    Ref<CameraPath> path;
    u8 unknown_24[0xC];
    s32 rows;
    s32 columns;
    float rowStep;
    float spacing;
    u8 unknown_40[0x4];
    float field_44;
    float field_48;
    u8 unknown_4C[0x20];
    SoldierList soldiers;
    u8 unknown_74[0x4];
    IndexList missing;
    u8 unknown_80[0x58];
    Ref<Landscape> landscape;
    u8 onLand;
    u8 unknown_DD[0x7];
    Ref<Ref<Prototype>> swimmers;
    u8 unknown_E8[0xC];
    Ref<Ref<Prototype>> walkers;
    u8 unknown_F8[0x8];
    WeightedIndex prototypePick;
    u8 unknown_104[0x10];
    Ref<Animation> animations;
    Ref<Animation> animationsEnd;
    u8 unknown_11C[0x4];
    WeightedIndex animationPick;
    u8 unknown_124[0xC];
    float field_130;
    u8 unknown_134[0x4];
    Vec3 halfSize;
    u8 unknown_144[0x40];
    float startTime;
    u8 unknown_188[0x8];
    float spreadTime;
    float rowStepSpread;
    float spacingSpread;
};
static_assert(sizeof(LandingLane) == 0x19C);
#pragma pack(pop)
}
