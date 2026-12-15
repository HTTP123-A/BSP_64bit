// xcamera_and_inputa93da0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_inputa93da0e {
#pragma pack(push, 1)
struct InputActionOwner;
struct CG;
struct Object_4;
struct GamepadForce;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;

struct InputActionOwner {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
};
static_assert(sizeof(InputActionOwner) == 0x24);
struct CG {
    s32 vtable;
};
static_assert(sizeof(CG) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct GamepadForce {
    u8 unknown_0[0x10];
    float field_10;
    u8 unknown_14[0x1F8];
    Object_4 field_20C;
};
static_assert(sizeof(GamepadForce) == 0x214);
struct Object_5 {
    s32 field_0;
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<GamepadForce> gamepadForce_0;
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x10];
    Ref<Object_8> field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_8 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    u8 unknown_0[0xB8];
    Ref<Ref<GamepadForce>> field_B8;
    s32 field_BC;
};
static_assert(sizeof(Object_9) == 0xC0);
struct Object_10 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
#pragma pack(pop)
}
