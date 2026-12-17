#pragma once
#include "../auto/auto_support.h"

namespace game::ships_landing_troop_group_tick {
#pragma pack(push, 1)
struct Vec4 {
    float x, y, z, w;
};
struct Matrix {
    Vec4 right, up, ahead;
    Vec3 place;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct EntityPose {
    u32 table;
    u8 unknown_4[0xC4];
    u8 worldIsNew;
    u8 unknown_C9[0x3];
    Matrix world;
};
static_assert(sizeof(EntityPose) == 0x10C);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> next;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Soldier {
    u32 table;
    u8 unknown_4[0x44];
    Ref<SceneNode> nodes;
    u8 unknown_4C[0x10];
    u8 isShown;
    u8 unknown_5D[0x17];
    Matrix local;
    u8 unknown_B4[0x14];
    u8 worldIsNew;
    u8 unknown_C9[0x43];
    u8 inverseIsNew;
};
static_assert(sizeof(Soldier) == 0x10D);
struct SoldierKind {
    u8 unknown_0[0x38];
    u8 staysUpright;
};
static_assert(sizeof(SoldierKind) == 0x39);
struct Member {
    Ref<Member> next;
    u32 unknown_4;
    Ref<SoldierKind> kind;
    Ref<Soldier> soldier;
    u32 unknown_10;
    float pathTime;
    u32 path;
    u8 unknown_1C[0x18];
    s32 state;
};
static_assert(sizeof(Member) == 0x38);
struct MemberList {
    u32 unknown_0;
    Ref<Member> end;                                                      // a ring: end->next is the first
    u32 count;
};
static_assert(sizeof(MemberList) == 0xC);
struct Landscape {
    u8 unknown_0[0xA8];
    float heightOffset;
};
static_assert(sizeof(Landscape) == 0xAC);
struct ShipLink {
    u32 ship;
    u32 unknown_4;
    u32 ship2;
};
static_assert(sizeof(ShipLink) == 0xC);
struct LandingTroopGroup {
    u8 unknown_0[0x20];
    u8 endsWhenEmpty;
    u8 unknown_21[0x33];
    Ref<Landscape> landscape;
    Matrix toScreen;
    u8 unknown_98[0x4];
    u8 box[0x18];
    MemberList lists[3];
    Ref<ShipLink> link;
    Ref<EntityPose> ship;
};
static_assert(sizeof(LandingTroopGroup) == 0xE0);
struct Game {
    u8 unknown_0[0x21D0];
    u32 landingTroops;
};
static_assert(sizeof(Game) == 0x21D4);
#pragma pack(pop)
}
