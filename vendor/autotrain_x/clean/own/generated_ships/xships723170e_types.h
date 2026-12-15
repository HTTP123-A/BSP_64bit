// xships723170e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships723170e {
#pragma pack(push, 1)
struct PartShape;

struct PartShape {
    u8 unknown_0[0x38];
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
};
static_assert(sizeof(PartShape) == 0x50);
#pragma pack(pop)
}
