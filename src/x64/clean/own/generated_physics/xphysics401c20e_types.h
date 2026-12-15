// xphysics401c20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysics401c20e {
#pragma pack(push, 1)
struct Vec3d;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct IntersectTask2_CollisionSystem_Dyn;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;

struct Vec3d {
    double x;
    double y;
    double z;
};
static_assert(sizeof(Vec3d) == 0x18);
struct Object_2 {
    double field_0;
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_2) == 0x18);
struct Object_3 {
    double field_0;
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_4 {
    double field_0;
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    double field_0;
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_5) == 0x18);
struct IntersectTask2_CollisionSystem_Dyn {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(IntersectTask2_CollisionSystem_Dyn) == 0x14);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x8];
    Ref<Object_9> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 items_0[536];
    u8 unknown_218[0x109E8];
    u16 items_10C00[1];
    u8 unknown_10C02[0xFE];
    u16 field_10D00;
    u8 unknown_10D02[0x2];
};
static_assert(sizeof(Object_11) == 0x10D04);
#pragma pack(pop)
}
