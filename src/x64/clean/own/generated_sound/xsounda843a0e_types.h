// xsounda843a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda843a0e {
#pragma pack(push, 1)
struct PooledStringList;
struct SoundResourceCacheRecord;

struct PooledStringList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PooledStringList) == 0x4);
struct SoundResourceCacheRecord {
    s32 field_0;
    s32 field_4;
    PooledStringList field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(SoundResourceCacheRecord) == 0x2C);
#pragma pack(pop)
}
