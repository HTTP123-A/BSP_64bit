// xscript9726d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript9726d0e {
#pragma pack(push, 1)
struct ExitZoneSubscription;
struct ArchiveReader;
struct FailureSubscription;

struct ExitZoneSubscription {
    u8 unknown_0[0x4];
    u32 values;
    u8 unknown_8[0x4];
    u32 entity;
    u8 unknown_10[0xC];
    u32 exited;
};
static_assert(sizeof(ExitZoneSubscription) == 0x20);
struct ArchiveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReader) == 0x4);
struct FailureSubscription {
    u8 unknown_0[0x4];
    u32 values;
    u8 unknown_8[0x4];
    u32 entity;
    u8 unknown_10[0xC];
    u32 failureType;
    u8 unknown_20[0xC];
    u32 duration;
};
static_assert(sizeof(FailureSubscription) == 0x30);
#pragma pack(pop)
}
