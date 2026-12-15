// xmission47eb80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission47eb80e {
#pragma pack(push, 1)
struct Bad_alloc_std;
struct Exception_std;
struct Record4C;
struct Object_4;
struct Object_5;
struct CharacterString;
struct Logic_error_std;
struct Object_8;
struct Object_9;
struct GameClassRegistry;
struct Object_11;
struct Object_13;
struct Object_12;
struct Object_14;
struct Object_15;
struct Game;
struct MissionScoring;
struct Object_18;

struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Record4C {
    u8 items_0[76];
    u32 field_4C;
};
static_assert(sizeof(Record4C) == 0x50);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    Ref<Object_4> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
};
static_assert(sizeof(Object_5) == 0x4C);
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
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    Ref<Object_8> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct GameClassRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameClassRegistry) == 0x4);
struct Object_11 {
    Ref<Object_13> field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    Object_13 field_4;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
    u8 unknown_C[0x8];
    Ref<Object_15> field_14;
};
static_assert(sizeof(Object_14) == 0x18);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Game {
    u8 unknown_0[0x18EC];
    s32 localPlayer;
};
static_assert(sizeof(Game) == 0x18F0);
struct MissionScoring {
    u8 unknown_0[0x21A0];
    Ref<Object_18> field_21A0;
};
static_assert(sizeof(MissionScoring) == 0x21A4);
struct Object_18 {
    u8 unknown_0[0x4];
    u8 items_4[644];
    u8 unknown_288[0x119C];
    s32 field_1424;
};
static_assert(sizeof(Object_18) == 0x1428);
#pragma pack(pop)
}
