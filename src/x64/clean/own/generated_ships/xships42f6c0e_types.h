// xships42f6c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships42f6c0e {
#pragma pack(push, 1)
struct SubmarineCamera;
struct EntityPose;
struct Unit;
struct MovieAction;
struct SubmarineUnit;
struct Object_8;
struct BuoyClassRegistry;
struct Object_9;

struct SubmarineCamera {
    u8 unknown_0[0x3E8];
    s32 field_3E8;
    u8 unknown_3EC[0x8];
    s32 field_3F4;
    float field_3F8;
    float field_3FC;
    float field_400;
    u8 field_404;
    u8 field_405;
    u8 unknown_406[0x6];
    s32 field_40C;
};
static_assert(sizeof(SubmarineCamera) == 0x410);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0x1164];
    s32 field_1268;
    u8 unknown_126C[0x15];
    u8 field_1281;
    u8 unknown_1282[0x2];
};
static_assert(sizeof(EntityPose) == 0x1284);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct MovieAction {
    u8 unknown_0[0x2C];
    String enumText;
};
static_assert(sizeof(MovieAction) == 0x34);
struct SubmarineUnit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SubmarineUnit) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct BuoyClassRegistry {
    s32 field_0;
    Object_8 field_4;
};
static_assert(sizeof(BuoyClassRegistry) == 0x10);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    Ref<Object_9> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_9) == 0x1C);
#pragma pack(pop)
}
