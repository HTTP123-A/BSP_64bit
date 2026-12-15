// xscenebf2b90_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebf2b90_lc2 {
#pragma pack(push, 1)
struct CriticalSection;
struct ErrorContextMap;
struct ErrorReporter;

struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct ErrorContextMap {
    u8 unknown_0[0x4];
    Ref<s32> head;
    s32 size;
};
static_assert(sizeof(ErrorContextMap) == 0xC);
struct ErrorReporter {
    s32 field_0;
    CriticalSection field_4;
    u8 unknown_8[0x4];
    ErrorContextMap field_C;
};
static_assert(sizeof(ErrorReporter) == 0x18);
#pragma pack(pop)
}
