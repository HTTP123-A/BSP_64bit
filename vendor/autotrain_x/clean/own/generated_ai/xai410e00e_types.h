// xai410e00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai410e00e {
#pragma pack(push, 1)
struct TimeFreqPair;
struct Object_2;
struct ArchiveWriterRef;
struct BotStatePairs;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_9;
struct BotStateRegistry;
struct Object_10;
struct Object_11;
struct Object_12;
struct LegacySboString;
struct Logic_error_std;
struct Object_15;

struct TimeFreqPair {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(TimeFreqPair) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct ArchiveWriterRef {
    s32 field_0;
    s32 field_4;
    Ref<Object_2> field_8;
};
static_assert(sizeof(ArchiveWriterRef) == 0xC);
struct BotStatePairs {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(BotStatePairs) == 0xC);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct BotStateRegistry {
    s32 profileWord00;
    Object_9 field_4;
    s32 field_10;
};
static_assert(sizeof(BotStateRegistry) == 0x14);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
    u8 unknown_4[0x8];
    LegacySboString field_C;
};
static_assert(sizeof(Logic_error_std) == 0x28);
struct Object_15 {
    Ref<Object_15> field_0;
};
static_assert(sizeof(Object_15) == 0x4);
#pragma pack(pop)
}
