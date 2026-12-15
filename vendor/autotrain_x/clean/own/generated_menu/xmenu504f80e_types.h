// xmenu504f80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu504f80e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct TacticalLibraryEntry;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_11;
struct AwardRecord;

struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct TacticalLibraryEntry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TacticalLibraryEntry) == 0x4);
struct Object_4 {
    u8 unknown_0[0x8];
    Ref<TacticalLibraryEntry> tacticalLibraryEntry_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<TacticalLibraryEntry> tacticalLibraryEntry_4;
    Ref<TacticalLibraryEntry> tacticalLibraryEntry_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    s32 field_0;
    float field_4;
    s32 field_8;
    u8 field_C;
    u8 field_D;
    u8 unknown_E[0x2];
    String field_10;
    u32 field_18;
    u8 unknown_1C[0xC];
    s32 field_28;
};
static_assert(sizeof(Object_7) == 0x2C);
struct Object_9 {
    s32 field_0;
    float field_4;
    s32 field_8;
    u8 field_C;
    u8 field_D;
    u8 unknown_E[0x2];
    String field_10;
    u32 field_18;
    u8 unknown_1C[0xC];
    s32 field_28;
};
static_assert(sizeof(Object_9) == 0x2C);
struct Object_10 {
    s32 field_0;
    float field_4;
    s32 field_8;
    u8 field_C;
    u8 field_D;
    u8 unknown_E[0x2];
    String field_10;
    u32 field_18;
    u8 unknown_1C[0xC];
    s32 field_28;
};
static_assert(sizeof(Object_10) == 0x2C);
struct Object_11 {
    s32 field_0;
    float field_4;
    s32 field_8;
    u8 field_C;
    u8 field_D;
    u8 unknown_E[0x2];
    String field_10;
    u32 field_18;
    u8 unknown_1C[0xC];
    s32 field_28;
};
static_assert(sizeof(Object_11) == 0x2C);
struct AwardRecord {
    s32 text00;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x24];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
};
static_assert(sizeof(AwardRecord) == 0x54);
#pragma pack(pop)
}
