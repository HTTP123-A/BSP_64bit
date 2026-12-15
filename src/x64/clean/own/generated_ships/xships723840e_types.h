// xships723840e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships723840e {
#pragma pack(push, 1)
struct UnitPartCollision;
struct UnitPartCollisionShape;
struct GeomMesh;

struct UnitPartCollision {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(UnitPartCollision) == 0x14);
struct UnitPartCollisionShape {
    u8 unknown_0[0x1C];
    s32 node;
    u8 unknown_20[0x4];
    Ref<GeomMesh> owner;
};
static_assert(sizeof(UnitPartCollisionShape) == 0x28);
struct GeomMesh {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeomMesh) == 0x4);
#pragma pack(pop)
}
