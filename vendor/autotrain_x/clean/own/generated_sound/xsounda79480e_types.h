// xsounda79480e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda79480e {
#pragma pack(push, 1)
struct LogicalDialogRecord;
struct StreamedDialogManager;
struct Object_4;
struct SoundStreamTable;

struct LogicalDialogRecord {
    u8 unknown_0[0x18];
};
static_assert(sizeof(LogicalDialogRecord) == 0x18);
struct StreamedDialogManager {
    u8 unknown_0[0x10];
    LogicalDialogRecord items_10[1];
    u8 unknown_28[0x198];
    Ref<Object_4> items_1C0[1];
};
static_assert(sizeof(StreamedDialogManager) == 0x1C4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct SoundStreamTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundStreamTable) == 0x4);
#pragma pack(pop)
}
