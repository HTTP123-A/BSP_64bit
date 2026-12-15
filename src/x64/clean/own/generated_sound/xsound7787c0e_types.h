// xsound7787c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound7787c0e {
#pragma pack(push, 1)
struct VoiceMuteTable;
struct Math;
struct PlaneEngineSound;
struct Object_4;

struct VoiceMuteTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceMuteTable) == 0x4);
struct Math {
    s32 field_0;
    float field_4;
    s32 field_8;
};
static_assert(sizeof(Math) == 0xC);
struct PlaneEngineSound {
    u8 unknown_0[0x10];
    Ref<Object_4> field_10;
    Math field_14;
    Math field_20;
};
static_assert(sizeof(PlaneEngineSound) == 0x2C);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
