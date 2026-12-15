// xscene8f4c50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8f4c50e {
#pragma pack(push, 1)
struct Object_2;
struct PropertyLibraryMap;
struct Object_4;
struct Object_5;
struct EnumSymbolMap;
struct CEnum;

struct Object_2 {
    Ref<String> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct PropertyLibraryMap {
    u8 unknown_0[0x4];
    s32 field_4;
    Object_2 field_8;
};
static_assert(sizeof(PropertyLibraryMap) == 0x10);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x500];
    u16 items_500[1];
    u8 unknown_502[0x7E];
    u16 field_580;
    u8 unknown_582[0x2];
};
static_assert(sizeof(Object_5) == 0x584);
struct EnumSymbolMap {
    s32 field_0;
};
static_assert(sizeof(EnumSymbolMap) == 0x4);
struct CEnum {
    s32 field_0;
    EnumSymbolMap field_4;
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0xFC];
    s32 field_10C;
    s32 field_110;
    String field_114;
    u8 field_11C;
    u8 unknown_11D[0x3];
};
static_assert(sizeof(CEnum) == 0x120);
#pragma pack(pop)
}
