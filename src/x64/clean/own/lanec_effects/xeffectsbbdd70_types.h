// xeffectsbbdd70_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsbbdd70 {
#pragma pack(push, 1)
struct Atmosphere;

struct Atmosphere {
    u8 unknown_0[0x38];
    float field_38;
};
static_assert(sizeof(Atmosphere) == 0x3C);
#pragma pack(pop)
}
