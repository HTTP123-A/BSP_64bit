// xsounda7d910e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7d910e {
#pragma pack(push, 1)
struct SoundListenerTable;
struct Object_2;
struct SoundRetainedSourceRecord;
struct RetainedSoundChannel;

struct SoundListenerTable {
    Ref<Ref<Object_2>> data;
    s32 count;
    s32 strings;
};
static_assert(sizeof(SoundListenerTable) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct SoundRetainedSourceRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundRetainedSourceRecord) == 0x4);
struct RetainedSoundChannel {
    s32 vtable;
    u8 unknown_4[0x18];
    u8 paused;
    u8 unknown_1D[0x37];
    s32 handle;
    u8 wasSilent;
    u8 silent;
    u8 ended;
    u8 unknown_5B[0x1];
    SoundRetainedSourceRecord source;
    u8 unknown_60[0x10];
    float scale;
};
static_assert(sizeof(RetainedSoundChannel) == 0x74);
#pragma pack(pop)
}
