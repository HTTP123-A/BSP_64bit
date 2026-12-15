// xsharedbedf90_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbedf90 {
#pragma pack(push, 1)
struct FrameClock;

struct FrameClock {
    u8 unknown_0[0x20];
    u32 current;
};
static_assert(sizeof(FrameClock) == 0x24);
#pragma pack(pop)
}
