// xsavebb4db0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsavebb4db0e {
#pragma pack(push, 1)
struct PakArchiveRegistry;
struct MPKG;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;

struct PakArchiveRegistry {
    s32 enabled04;
    s32 providerLimit0c;
    s32 list10;
    s32 list14;
    s32 list18;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(PakArchiveRegistry) == 0x1C);
struct MPKG {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
    Ref<Object_7> field_C;
    u32 field_10;
    u16 field_14;
    u8 unknown_16[0x2];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(MPKG) == 0x28);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 items_0[36];
};
static_assert(sizeof(Object_5) == 0x24);
struct Object_6 {
    u8 unknown_0[0xE];
    u16 field_E;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u16 field_20;
    u16 field_22;
    u16 field_24;
    u8 unknown_26[0xA];
    s32 field_30;
};
static_assert(sizeof(Object_6) == 0x34);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
#pragma pack(pop)
}
