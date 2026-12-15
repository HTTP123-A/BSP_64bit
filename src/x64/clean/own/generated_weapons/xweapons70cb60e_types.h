// xweapons70cb60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons70cb60e {
#pragma pack(push, 1)
struct FlakProjectile;
struct Bullet;
struct LuaTrigger;
struct TickSubnode;
struct CommandControllerBase;
struct Object_6;

struct FlakProjectile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FlakProjectile) == 0x4);
struct Bullet {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0xD0];
    s32 field_244;
};
static_assert(sizeof(Bullet) == 0x248);
struct LuaTrigger {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaTrigger) == 0x4);
struct TickSubnode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TickSubnode) == 0x4);
struct CommandControllerBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandControllerBase) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
