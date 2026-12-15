// xweapons74cda0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons74cda0e {
#pragma pack(push, 1)
struct LandVehicle;
struct FiringGunRegistry;
struct Object_4;
struct Profile;
struct RawStringTree;
struct Object_6;

struct LandVehicle {
    u8 unknown_0[0x738];
    s32 field_738;
};
static_assert(sizeof(LandVehicle) == 0x73C);
struct FiringGunRegistry {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(FiringGunRegistry) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Profile {
    u8 unknown_0[0x70];
    u32 field_70;
    u8 unknown_74[0x8];
    Object_4 field_7C;
};
static_assert(sizeof(Profile) == 0x88);
struct RawStringTree {
    Ref<Object_4> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(RawStringTree) == 0x8);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_6) == 0xC);
#pragma pack(pop)
}
