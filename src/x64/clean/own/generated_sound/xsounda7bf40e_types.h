// xsounda7bf40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7bf40e {
#pragma pack(push, 1)
struct SoundChannel;
struct SoundEntryArray;
struct Object_3;
struct SoundClassTable;
struct Object_5;
struct SoundClass;
struct SoundRetainedSourceRecord;
struct Object_9;
struct Object_10;

struct SoundChannel {
    s32 vtable;
    u8 unknown_4[0x50];
    s32 handle;
};
static_assert(sizeof(SoundChannel) == 0x58);
struct SoundEntryArray {
    Ref<Ref<Object_3>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundEntryArray) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct SoundClassTable {
    Ref<Ref<Object_5>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundClassTable) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct SoundClass {
    s32 vtable;
    s32 references;
    s32 field_8;
    u8 paused;
    u8 unknown_D[0x3];
    float volume;
    float fade;
    String field_18;
};
static_assert(sizeof(SoundClass) == 0x20);
struct SoundRetainedSourceRecord {
    Ref<Object_10> source;
    String name;
    float field_C;
    float field_10;
};
static_assert(sizeof(SoundRetainedSourceRecord) == 0x14);
struct Object_9 {
    Ref<Object_10> field_0;
    String field_4;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
#pragma pack(pop)
}
