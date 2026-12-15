// xshared746e65m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared746e65m {
#pragma pack(push, 1)
struct PointsArray;
struct VehicleClass;
struct CharacterString;
struct Object_4;
struct GameResource;

struct PointsArray {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(PointsArray) == 0x8);
struct VehicleClass {
    u8 unknown_0[0x50];
    Ref<GameResource> gameResource_50;
    u8 unknown_54[0xEC];
    PointsArray field_140;
    s32 field_148;
};
static_assert(sizeof(VehicleClass) == 0x14C);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Object_4 {
    u8 unknown_0[0x48];
    Ref<Vec3> field_48;
};
static_assert(sizeof(Object_4) == 0x4C);
struct GameResource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameResource) == 0x4);
#pragma pack(pop)
}
