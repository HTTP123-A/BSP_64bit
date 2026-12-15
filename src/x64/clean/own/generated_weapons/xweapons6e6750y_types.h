// xweapons6e6750y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6e6750y {
#pragma pack(push, 1)
struct ProjectileTickableEntity;
struct Object_2;
struct EntityPose;
struct Object_4;
struct Object_5;
struct CommandTarget;
struct CommandControllerBase;
struct Object_8;
struct EntityPathSource;
struct Object_11;
struct Entity;
struct EntityCommand;
struct Object_14;
struct MissionEvents;

struct ProjectileTickableEntity {
    u8 unknown_0[0x3C];
    Ref<Object_4> field_3C;
};
static_assert(sizeof(ProjectileTickableEntity) == 0x40);
struct Object_2 {
    u8 unknown_0[0x114];
    s32 field_114;
    s32 field_118;
};
static_assert(sizeof(Object_2) == 0x11C);
struct EntityPose {
    u32 table;
    u8 unknown_4[0x50];
    s32 field_54;
    u8 unknown_58[0x70];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    u32 field_FC;
};
static_assert(sizeof(EntityPose) == 0x100);
struct Object_4 {
    u8 unknown_0[0xC];
    Ref<Object_5> field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct CommandTarget {
    u8 isUnit;
    u8 unknown_1[0x3];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct CommandControllerBase {
    u8 unknown_0[0x34];
    Ref<EntityPose> entityPose_34;
    u8 unknown_38[0xC];
    u8 field_44;
    u8 unknown_45[0x7];
    u8 field_4C;
    u8 unknown_4D[0x7];
    Ref<Object_11> field_54;
    u8 items_58[1];
    u8 unknown_59[0x12F];
    Ref<Object_11> field_188;
    u8 items_18C[1];
    u8 unknown_18D[0x17];
    Ref<Object_14> field_1A4;
};
static_assert(sizeof(CommandControllerBase) == 0x1A8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct EntityPathSource {
    u8 unknown_0[0x8];
    String field_8;
};
static_assert(sizeof(EntityPathSource) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Entity {
    u8 unknown_0[0x54];
    s32 side;
};
static_assert(sizeof(Entity) == 0x58);
struct EntityCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityCommand) == 0x4);
struct Object_14 {
    u8 unknown_0[0x8];
    Object_8 field_8;
    EntityCommand field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct MissionEvents {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEvents) == 0x4);
#pragma pack(pop)
}
