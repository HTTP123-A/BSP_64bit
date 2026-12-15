// xrenderb48d80_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb48d80 {
#pragma pack(push, 1)
struct LogicalIndexStream;

struct LogicalIndexStream {
    u8 unknown_0[0xC];
    s32 offset;
    s32 field_10;
    s32 indexCount;
    s32 format;
};
static_assert(sizeof(LogicalIndexStream) == 0x1C);
#pragma pack(pop)
}
