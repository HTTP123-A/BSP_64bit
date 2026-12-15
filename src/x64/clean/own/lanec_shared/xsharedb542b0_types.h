// xsharedb542b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedb542b0 {
#pragma pack(push, 1)
struct MshdVersionPointers;
struct MshdLodPhase;
struct Object_3;

struct MshdVersionPointers {
    Ref<Ref<Object_3>> field_0;
};
static_assert(sizeof(MshdVersionPointers) == 0x4);
struct MshdLodPhase {
    s32 index;
    u8 unknown_4[0x8];
    MshdVersionPointers versions;
    u32 field_10;
};
static_assert(sizeof(MshdLodPhase) == 0x14);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
#pragma pack(pop)
}
