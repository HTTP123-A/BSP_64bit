// xnetworka47a20_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka47a20 {
#pragma pack(push, 1)
struct XLiveSystem;
struct Object_2;
struct PooledString;
struct MovieDecoder;

struct XLiveSystem {
    u32 table;
};
static_assert(sizeof(XLiveSystem) == 0x4);
struct Object_2 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct PooledString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PooledString) == 0x4);
struct MovieDecoder {
    u8 unknown_0[0x9];
    u8 finished;
    u8 unknown_A[0x2];
};
static_assert(sizeof(MovieDecoder) == 0xC);
#pragma pack(pop)
}
