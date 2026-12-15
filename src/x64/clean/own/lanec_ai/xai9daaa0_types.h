// xai9daaa0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9daaa0 {
#pragma pack(push, 1)
struct Vt00D056D0;
struct ShipAi;
struct Object_3;

struct Vt00D056D0 {
    s32 field_0;
};
static_assert(sizeof(Vt00D056D0) == 0x4);
struct ShipAi {
    s32 turnBudget08;
    s32 field_4;
    u8 navigation;
    u8 unknown_9[0xB2F];
    u8 field_B38;
    u8 unknown_B39[0x3];
};
static_assert(sizeof(ShipAi) == 0xB3C);
struct Object_3 {
    u8 unknown_0[0x234];
    float field_234;
    u8 unknown_238[0x64];
    float field_29C;
};
static_assert(sizeof(Object_3) == 0x2A0);
#pragma pack(pop)
}
