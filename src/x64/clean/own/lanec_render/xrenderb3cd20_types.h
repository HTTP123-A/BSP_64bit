// xrenderb3cd20_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb3cd20 {
#pragma pack(push, 1)
struct D3D9Surface;

struct D3D9Surface {
    u8 unknown_0[0x20];
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(D3D9Surface) == 0x28);
#pragma pack(pop)
}
