// xscript9725b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript9725b0e {
#pragma pack(push, 1)
struct HitSubscription;
struct ArchiveReader;

struct HitSubscription {
    u8 unknown_0[0x4];
    u32 values;
    u8 unknown_8[0x4];
    u32 target;
    u8 unknown_10[0xC];
    u32 targetDevice;
    u8 unknown_20[0xC];
    u32 attacker;
    u8 unknown_30[0xC];
    u32 attackType;
    u8 unknown_40[0xC];
    u32 attackerPlayerIndex;
    u8 unknown_50[0xC];
    u32 damageCaused;
    u8 unknown_60[0x8];
    u32 fireCaused;
    u8 unknown_6C[0x8];
    u32 leakCaused;
};
static_assert(sizeof(HitSubscription) == 0x78);
struct ArchiveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReader) == 0x4);
#pragma pack(pop)
}
