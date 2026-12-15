// xrenderb3ccf0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb3ccf0 {
#pragma pack(push, 1)
struct D3D9Surface;

struct D3D9Surface {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(D3D9Surface) == 0x20);
#pragma pack(pop)
}
