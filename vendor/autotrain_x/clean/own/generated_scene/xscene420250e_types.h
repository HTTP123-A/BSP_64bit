// xscene420250e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene420250e {
#pragma pack(push, 1)
struct PhysicalStream;
struct Object_2;
struct Object_3;
struct Object_4;
struct CharacterString;
struct Logic_error_std;

struct PhysicalStream {
    s32 vtable;
    s32 references;
    s32 physical;
    u8 unknown_C[0x4];
    u32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    u64 field_18;
};
static_assert(sizeof(PhysicalStream) == 0x20);
struct Object_2 {
    s32 field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    u8 unknown_8[0x24];
    float field_2C;
    float field_30;
    float field_34;
    u8 unknown_38[0x18];
    u32 field_50;
};
static_assert(sizeof(Object_3) == 0x54);
struct Object_4 {
    u8 unknown_0[0x38];
    float field_38;
    u8 unknown_3C[0x8];
    Vec3 field_44;
};
static_assert(sizeof(Object_4) == 0x50);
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
#pragma pack(pop)
}
