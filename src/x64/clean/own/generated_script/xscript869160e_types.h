// xscript869160e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript869160e {
#pragma pack(push, 1)
struct EffectSquareRumble;
struct LuaObject;
struct EffectSplash;

struct EffectSquareRumble {
    u8 unknown_0[0x2C];
    u8 field_2C;
    u8 unknown_2D[0x3];
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(EffectSquareRumble) == 0x40);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct EffectSplash {
    u8 unknown_0[0x20];
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(EffectSplash) == 0x2C);
#pragma pack(pop)
}
