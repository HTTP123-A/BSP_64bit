// xsounda84450e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda84450e {
#pragma pack(push, 1)
struct SoundResourceCacheRecords;
struct SoundResourceCacheRecord;

struct SoundResourceCacheRecords {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundResourceCacheRecords) == 0xC);
struct SoundResourceCacheRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundResourceCacheRecord) == 0xC);
#pragma pack(pop)
}
