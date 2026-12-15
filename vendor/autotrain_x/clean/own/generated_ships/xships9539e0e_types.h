// xships9539e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships9539e0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct UnitInstance;
struct InGameHudRoot;

struct Object_1 {
    u8 unknown_0[0x630];
    s32 field_630;
};
static_assert(sizeof(Object_1) == 0x634);
struct Object_2 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x36F];
    Ref<UnitInstance> unitInstance_3D0;
};
static_assert(sizeof(Object_2) == 0x3D4);
struct Object_3 {
    u8 unknown_0[0x40];
    Ref<InGameHudRoot> inGameHudRoot_40;
};
static_assert(sizeof(Object_3) == 0x44);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct InGameHudRoot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameHudRoot) == 0x4);
#pragma pack(pop)
}
