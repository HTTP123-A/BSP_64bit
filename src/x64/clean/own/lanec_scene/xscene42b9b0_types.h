// xscene42b9b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene42b9b0 {
#pragma pack(push, 1)
struct StationaryProp;
struct Object_2;
struct CameraMover;
struct Object_4;

struct StationaryProp {
    u8 unknown_0[0x3C];
    Ref<Object_4> field_3C;
    u8 unknown_40[0x84];
    s32 field_C4;
    u8 unknown_C8[0x24];
    float field_EC;
    u8 unknown_F0[0x4];
    float field_F4;
};
static_assert(sizeof(StationaryProp) == 0xF8);
struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct CameraMover {
    u8 unknown_0[0xC4];
    s32 field_C4;
};
static_assert(sizeof(CameraMover) == 0xC8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
