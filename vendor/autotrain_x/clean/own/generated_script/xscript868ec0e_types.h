// xscript868ec0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript868ec0e {
#pragma pack(push, 1)
struct EffectSplash;
struct LuaObject;
struct EffectConstRumble;
struct ConstantForceEvent;
struct EffectSlopeRumble;

struct EffectSplash {
    u8 unknown_0[0x20];
    s32 field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(EffectSplash) == 0x2C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct EffectConstRumble {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EffectConstRumble) == 0x4);
struct ConstantForceEvent {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ConstantForceEvent) == 0x4);
struct EffectSlopeRumble {
    u8 unknown_0[0x2C];
    float field_2C;
};
static_assert(sizeof(EffectSlopeRumble) == 0x30);
#pragma pack(pop)
}
