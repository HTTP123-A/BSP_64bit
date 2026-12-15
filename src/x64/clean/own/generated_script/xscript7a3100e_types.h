// xscript7a3100e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript7a3100e {
#pragma pack(push, 1)
struct ModifierCurve;
struct GoAroundModifier;
struct LuaObject;
struct Object_4;

struct ModifierCurve {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ModifierCurve) == 0x4);
struct GoAroundModifier {
    u8 unknown_0[0x8];
    float thetaLinearC;
    float rhoLinear10;
    float field_10;
    ModifierCurve field_14;
    u8 unknown_18[0xC];
    ModifierCurve field_24;
    u8 unknown_28[0xC];
    ModifierCurve field_34;
    u8 unknown_38[0xC];
    ModifierCurve field_44;
    u8 unknown_48[0xC];
    ModifierCurve field_54;
};
static_assert(sizeof(GoAroundModifier) == 0x58);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_4 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
