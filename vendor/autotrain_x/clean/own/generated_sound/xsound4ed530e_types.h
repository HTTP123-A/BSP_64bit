// xsound4ed530e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound4ed530e {
#pragma pack(push, 1)
struct SceneEnvironmentSound;
struct SceneProperty;
struct Object_4;

struct SceneEnvironmentSound {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(SceneEnvironmentSound) == 0x10);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    float field_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct Object_4 {
    u8 unknown_0[0xD68];
    float field_D68;
    float field_D6C;
};
static_assert(sizeof(Object_4) == 0xD70);
#pragma pack(pop)
}
