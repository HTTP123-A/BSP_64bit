// xships4e9910e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships4e9910e {
#pragma pack(push, 1)
struct SceneShipyard;
struct LandingPoint;
struct Object_4;
struct Object_5;
struct ScenePropertyBag;
struct SceneProperty;
struct SceneUnit;
struct Object_9;

struct SceneShipyard {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneShipyard) == 0x4);
struct LandingPoint {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandingPoint) == 0x4);
struct Object_4 {
    u8 unknown_0[0x154];
    String field_154;
};
static_assert(sizeof(Object_4) == 0x15C);
struct Object_5 {
    u8 unknown_0[0x19CC];
    s32 field_19CC;
};
static_assert(sizeof(Object_5) == 0x19D0);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
};
static_assert(sizeof(SceneProperty) == 0x8);
struct SceneUnit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneUnit) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
#pragma pack(pop)
}
