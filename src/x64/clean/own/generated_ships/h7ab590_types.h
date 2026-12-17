#pragma once
#include "../auto/auto_containers.h"

namespace game::h7ab590 {
#pragma pack(push, 1)
struct Node { u8 unknown_0[0xC]; Ref<void> sceneNode; };
struct SoldierClass { u8 unknown_0[0xEC]; Ref<void> field_EC; s32 field_F0; };
struct Soldier { u8 unknown_0[0x74]; Matrix local; };
struct CommandBuilding { u8 unknown_0[0xC8]; u8 worldValid; u8 unknown_C9[0x33]; Vec3 place; };
static_assert(sizeof(CommandBuilding) == 0x108);
struct MParatrooper {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0x8];
    s32 parent;
    u8 unknown_40[0x34];
    Matrix local;
    u8 unknown_B4[0x14];
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 place;
    u8 unknown_108[0x20C];
    Ref<SoldierClass> field_314;
    u8 unknown_318[0x14C];
    Ref<Node> field_464;
    u8 unknown_468[0x10];
    Ref<Soldier> soldier;
    u8 unknown_47C[0x10];
    Ref<CommandBuilding> commandBuilding;
    u8 isLanding;
};
static_assert(sizeof(MParatrooper) == 0x491);
#pragma pack(pop)
}
