// xscene718b30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene718b30e {
#pragma pack(push, 1)
struct GameResourceInstance;
struct Object_3;
struct ModelNoteNameEquals;
struct PartNamedRecord;
struct Object_5;
struct Object_6;
struct CharacterString;
struct Logic_error_std;
struct ResourceItem;

struct GameResourceInstance {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    u8 unknown_10[0x30];
    s32 field_40;
    s32 field_44;
    s32 field_48;
    u8 unknown_4C[0x4];
    s32 field_50;
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x4];
    s32 field_60;
    s32 field_64;
    s32 field_68;
    u8 unknown_6C[0x4];
    s32 field_70;
    s32 field_74;
    s32 field_78;
    u8 unknown_7C[0x4];
    s32 field_80;
    s32 field_84;
    s32 field_88;
};
static_assert(sizeof(GameResourceInstance) == 0x8C);
struct Object_3 {
    Ref<Object_3> field_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct ModelNoteNameEquals {
    u8 unknown_0[0x4];
    Object_3 field_4;
    u8 unknown_8[0xC];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(ModelNoteNameEquals) == 0x1C);
struct PartNamedRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PartNamedRecord) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_6) == 0x18);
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
struct ResourceItem {
    s32 table;
    u8 unknown_4[0x18];
    u8 field_1C;
    u8 unknown_1D[0xF];
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(ResourceItem) == 0x34);
#pragma pack(pop)
}
