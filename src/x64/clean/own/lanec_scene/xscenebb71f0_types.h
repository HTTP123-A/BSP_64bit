// xscenebb71f0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebb71f0 {
#pragma pack(push, 1)
struct Object_1;
struct MpakDirectoryRecord;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<MpakDirectoryRecord> mpakDirectoryRecord_4;
    Ref<MpakDirectoryRecord> mpakDirectoryRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct MpakDirectoryRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MpakDirectoryRecord) == 0x4);
#pragma pack(pop)
}
