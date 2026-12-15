// xmenu622870e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu622870e {
#pragma pack(push, 1)
struct RewardsRecord10;
struct Object_3;
struct RewardsScreen;
struct RewardsScoreRow;
struct CharacterString;
struct Logic_error_std;
struct Object_8;
struct Object_9;
struct Object_10;

struct RewardsRecord10 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    String field_8;
};
static_assert(sizeof(RewardsRecord10) == 0x10);
struct Object_3 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    String field_8;
};
static_assert(sizeof(Object_3) == 0x10);
struct RewardsScreen {
    u8 unknown_0[0x58];
    s32 field_58;
};
static_assert(sizeof(RewardsScreen) == 0x5C);
struct RewardsScoreRow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RewardsScoreRow) == 0x4);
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
struct Object_8 {
    u8 unknown_0[0x8];
    Ref<RewardsScoreRow> rewardsScoreRow_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<RewardsScoreRow> rewardsScoreRow_4;
    Ref<RewardsScoreRow> rewardsScoreRow_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
#pragma pack(pop)
}
