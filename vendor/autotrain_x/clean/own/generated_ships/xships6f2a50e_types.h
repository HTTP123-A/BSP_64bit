// xships6f2a50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6f2a50e {
#pragma pack(push, 1)
struct CommandBuilding;
struct EntityPose;
struct Object_3;
struct Object_4;
struct GarrisonEntry;
struct Object_6;
struct ScenePropertyBag;

struct CommandBuilding {
    u8 unknown_0[0x764];
    Ref<Object_3> field_764;
    u8 unknown_768[0x2C];
    Ref<Object_4> field_794;
    Ref<EntityPose> entityPose_798;
};
static_assert(sizeof(CommandBuilding) == 0x79C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 field_FC;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct Object_4 {
    Ref<EntityPose> entityPose_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct GarrisonEntry {
    s32 field_0;
    u8 unknown_4[0x14];
    u32 field_18;
    u8 unknown_1C[0x3C];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
};
static_assert(sizeof(GarrisonEntry) == 0x64);
struct Object_6 {
    u8 unknown_0[0x58];
    Ref<ScenePropertyBag> scenePropertyBag_58;
    s32 field_5C;
    s32 field_60;
};
static_assert(sizeof(Object_6) == 0x64);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
#pragma pack(pop)
}
