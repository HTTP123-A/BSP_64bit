// xscript96e850e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript96e850e {
#pragma pack(push, 1)
struct KillSubscription;
struct ArchiveWriter;
struct Object_3;
struct ExitZoneSubscription;
struct Object_5;
struct ArchiveReader;

struct KillSubscription {
    u8 unknown_0[0x4];
    u32 values;
    s32 field_8;
    u32 conditions;
    u8 unknown_10[0xC];
    u32 lastAttacker;
    u8 unknown_20[0xC];
    u32 lastAttackerPlayerIndex;
};
static_assert(sizeof(KillSubscription) == 0x30);
struct ArchiveWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriter) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct ExitZoneSubscription {
    u8 unknown_0[0x8];
    s32 field_8;
    u32 entity;
    u8 unknown_10[0xC];
    u32 exited;
};
static_assert(sizeof(ExitZoneSubscription) == 0x20);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct ArchiveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReader) == 0x4);
#pragma pack(pop)
}
