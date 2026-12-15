// xshared4a6ba0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared4a6ba0e {
#pragma pack(push, 1)
struct Object_1;
struct GameClassRegistry;
struct PlanePart;
struct ShipExplosion;
struct ShipPart;
struct PtrVectorOwner00CE6F68;
struct Object_7;
struct Object_8;
struct SoldierRegistry;
struct Singleton00F8A71C;

struct Object_1 {
    u8 unknown_0[0x174];
    s32 field_174;
};
static_assert(sizeof(Object_1) == 0x178);
struct GameClassRegistry {
    s32 field_0;
};
static_assert(sizeof(GameClassRegistry) == 0x4);
struct PlanePart {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlanePart) == 0x4);
struct ShipExplosion {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ShipExplosion) == 0xC);
struct ShipPart {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipPart) == 0x4);
struct PtrVectorOwner00CE6F68 {
    s32 field_0;
    u8 unknown_4[0x14];
    Ref<Object_7> field_18;
    Ref<Object_7> field_1C;
    s32 field_20;
};
static_assert(sizeof(PtrVectorOwner00CE6F68) == 0x24);
struct Object_7 {
    Ref<Object_8> items_0[1];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct SoldierRegistry {
    s32 field_0;
};
static_assert(sizeof(SoldierRegistry) == 0x4);
struct Singleton00F8A71C {
    s32 field_0;
};
static_assert(sizeof(Singleton00F8A71C) == 0x4);
#pragma pack(pop)
}
