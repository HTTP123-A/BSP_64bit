// xsave973c50_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave973c50 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_5;
struct Object_6;
struct AmmoTypeSubscription;
struct WarningType9;
struct PowerupRandomNameMap;
struct WarningMessageTable;
struct Object_10;
struct Recon;
struct Object_12;
struct Object_13;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    Ref<Object_2> field_0;
    Ref<Object_2> field_4;
    Ref<Object_2> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_2) == 0x18);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct AmmoTypeSubscription {
    s32 vtable;
    String values;
    u8 unknown_C[0x4];
    Object_5 field_10;
    u8 unknown_1C[0x4];
    Object_6 field_20;
};
static_assert(sizeof(AmmoTypeSubscription) == 0x2C);
struct WarningType9 {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    float field_10;
    u8 unknown_14[0x58];
    s32 field_6C;
};
static_assert(sizeof(WarningType9) == 0x70);
struct PowerupRandomNameMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerupRandomNameMap) == 0x4);
struct WarningMessageTable {
    u8 unknown_0[0x108];
    PowerupRandomNameMap field_108;
};
static_assert(sizeof(WarningMessageTable) == 0x10C);
struct Object_10 {
    u8 unknown_0[0x18CC];
    Ref<Object_13> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_10) == 0x18F0);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x28];
    Ref<Recon> recon_28;
};
static_assert(sizeof(Object_13) == 0x2C);
#pragma pack(pop)
}
