// xshared410c00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared410c00e {
#pragma pack(push, 1)
struct BotStatePairs;
struct Object_2;
struct TimeFreqPair;
struct Object_4;
struct ArchiveReaderRef;

struct BotStatePairs {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(BotStatePairs) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct TimeFreqPair {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(TimeFreqPair) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct ArchiveReaderRef {
    s32 field_0;
    s32 field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(ArchiveReaderRef) == 0xC);
#pragma pack(pop)
}
