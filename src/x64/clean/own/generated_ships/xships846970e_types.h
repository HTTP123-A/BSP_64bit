// xships846970e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships846970e {
#pragma pack(push, 1)
struct LegacySboString;
struct EntityObserver;
struct ShipyardSlot;
struct Object_5;
struct Object_4;
struct CharacterString;
struct Logic_error_std;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;

struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(LegacySboString) == 0x20);
struct EntityObserver {
    s32 active10;
};
static_assert(sizeof(EntityObserver) == 0x4);
struct ShipyardSlot {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    LegacySboString field_10;
    s32 field_30;
    EntityObserver field_34;
};
static_assert(sizeof(ShipyardSlot) == 0x38);
struct Object_5 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_5) == 0x20);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_5 field_10;
    s32 field_30;
    u32 field_34;
};
static_assert(sizeof(Object_4) == 0x38);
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
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_10 {
    u8 unknown_0[0x8];
    Ref<Object_12> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
