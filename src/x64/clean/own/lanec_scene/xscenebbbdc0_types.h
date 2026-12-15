// xscenebbbdc0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebbbdc0 {
#pragma pack(push, 1)
struct RawInflateStream;
struct CausticsFactory;
struct ShoreWaveFactory;
struct WaterTextureSourceTable;

struct RawInflateStream {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(RawInflateStream) == 0xC);
struct CausticsFactory {
    s32 field_0;
};
static_assert(sizeof(CausticsFactory) == 0x4);
struct ShoreWaveFactory {
    s32 field_0;
};
static_assert(sizeof(ShoreWaveFactory) == 0x4);
struct WaterTextureSourceTable {
    s32 slots;
};
static_assert(sizeof(WaterTextureSourceTable) == 0x4);
#pragma pack(pop)
}
