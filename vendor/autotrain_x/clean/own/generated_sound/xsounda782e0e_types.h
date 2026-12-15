// xsounda782e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda782e0e {
#pragma pack(push, 1)
struct Object_3;
struct MusicDirector;
struct LogicalDialogRecord;
struct StreamedDialogManager;
struct SoundStream;
struct LogicalDialogConfiguration;
struct LogicalDialog;
struct Object_9;
struct Object_10;
struct Object_11;
struct DialogTable;

struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    String field_8;
};
static_assert(sizeof(Object_3) == 0x10);
struct MusicDirector {
    u8 unknown_0[0x4];
    Ref<SoundStream> soundStream_4;
    String field_8;
    u8 items_10[8];
    u8 unknown_18[0x1A8];
    Ref<Object_10> items_1C0[1];
    u8 unknown_1C4[0x44];
    s32 field_208;
    u8 unknown_20C[0x4];
    s32 field_210;
};
static_assert(sizeof(MusicDirector) == 0x214);
struct LogicalDialogRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalDialogRecord) == 0x4);
struct StreamedDialogManager {
    u8 unknown_0[0x4];
    Ref<SoundStream> soundStream_4;
    u8 unknown_8[0x8];
    String field_10;
    u8 unknown_18[0xC];
    float field_24;
    Ref<Object_10> field_28;
    float field_2C;
    LogicalDialogRecord field_30;
    u8 unknown_34[0x14];
    Ref<Object_10> field_48;
    u8 field_4C;
    u8 field_4D;
    u8 unknown_4E[0x2];
    s32 field_50;
};
static_assert(sizeof(StreamedDialogManager) == 0x54);
struct SoundStream {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x18];
    s32 field_20;
    u8 unknown_24[0x18];
    Ref<DialogTable> dialogTable_3C;
};
static_assert(sizeof(SoundStream) == 0x40);
struct LogicalDialogConfiguration {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalDialogConfiguration) == 0x4);
struct LogicalDialog {
    u8 unknown_0[0x4];
    Ref<SoundStream> soundStream_4;
    String field_8;
    LogicalDialogConfiguration field_10;
    s32 field_14;
    String field_18;
    u8 unknown_20[0x4];
    s32 field_24;
    Ref<Object_9> field_28;
    u8 unknown_2C[0x20];
    u8 field_4C;
    u8 unknown_4D[0x3];
};
static_assert(sizeof(LogicalDialog) == 0x50);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    Ref<Object_10> field_0;
    float field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct DialogTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DialogTable) == 0x4);
#pragma pack(pop)
}
