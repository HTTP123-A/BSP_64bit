// xsound98d3d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound98d3d0e {
#pragma pack(push, 1)
struct StreamedDialogLogical;

struct StreamedDialogLogical {
    u8 unknown_0[0x4E];
    u8 field_4E;
    u8 unknown_4F[0x1];
};
static_assert(sizeof(StreamedDialogLogical) == 0x50);
#pragma pack(pop)
}
