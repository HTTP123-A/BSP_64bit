// xsounda78ce0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda78ce0e {
#pragma pack(push, 1)
struct StreamedDialogManager;
struct Object_3;
struct DialogStreamTable;
struct SoundStreamTable;
struct StreamedDialogLogicalProfileA;
struct StreamedDialogLogicalProfileB;

struct StreamedDialogManager {
    s32 bindings;
    s32 field_4;
    s32 field_8;
    Ref<StreamedDialogManager> streamedDialogManager_C;
    u32 field_10;
    u8 unknown_14[0x1AC];
    u32 field_1C0;
    u8 unknown_1C4[0x44];
    s32 field_208;
    u8 unknown_20C[0x4];
    s32 field_210;
    u8 field_214;
    u8 field_215;
    u8 unknown_216[0x2];
    float field_218;
    float field_21C;
    float field_220;
    float field_224;
    float field_228;
    Ref<DialogStreamTable> dialogStreamTable_22C;
    s32 field_230;
};
static_assert(sizeof(StreamedDialogManager) == 0x234);
struct Object_3 {
    Ref<DialogStreamTable> dialogStreamTable_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct DialogStreamTable {
    u32 table;
    s32 field_4;
    s32 channels;
    s32 field_C;
    s32 field_10;
    float volume;
    s32 totalChannels;
    u8 loop;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(DialogStreamTable) == 0x20);
struct SoundStreamTable {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    float field_14;
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SoundStreamTable) == 0x20);
struct StreamedDialogLogicalProfileA {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamedDialogLogicalProfileA) == 0x4);
struct StreamedDialogLogicalProfileB {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamedDialogLogicalProfileB) == 0x4);
#pragma pack(pop)
}
