// xmenubf1f50_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenubf1f50_lc2 {
#pragma pack(push, 1)
struct ErrorReporter;

struct ErrorReporter {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(ErrorReporter) == 0xC);
#pragma pack(pop)
}
