// xships7ab230e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships7ab230e {
#pragma pack(push, 1)
struct MParatrooper;
struct SessionMessage;
struct Object_3;
struct Object_4;
struct Object_5;
struct World;

struct MParatrooper {
    u8 unknown_0[0x3BC];
    Ref<Object_4> field_3BC;
    u8 unknown_3C0[0xBC];
    Vec3 field_47C;
    u8 unknown_488[0x30];
    s32 field_4B8;
};
static_assert(sizeof(MParatrooper) == 0x4BC);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    float entries;
    float field_24;
    float field_28;
};
static_assert(sizeof(SessionMessage) == 0x2C);
struct Object_3 {
    u8 unknown_0[0x19CC];
    Ref<World> world_19CC;
    u8 unknown_19D0[0x614];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1A4];
    u8 field_218C;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Object_3) == 0x2190);
struct Object_4 {
    u8 unknown_0[0x180];
    s32 field_180;
};
static_assert(sizeof(Object_4) == 0x184);
struct Object_5 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0xF];
    Vec3 field_20;
};
static_assert(sizeof(Object_5) == 0x2C);
struct World {
    u8 unknown_0[0x4];
};
static_assert(sizeof(World) == 0x4);
#pragma pack(pop)
}
