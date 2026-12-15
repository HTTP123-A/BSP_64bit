// xweapons435390_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons435390 {
#pragma pack(push, 1)
struct BombViewCamera;
struct LocaleNodePool;
struct Object_3;
struct Object_5;
struct Object_4;
struct Object_6;
struct Object_7;
struct ContentPackageList;
struct Object_9;
struct Object_11;
struct Object_10;
struct Object_12;
struct GunBase;
struct Out_of_range_std;
struct Bad_alloc_std;
struct Exception_std;
struct Object_17;
struct Object_18;
struct CharacterString;
struct Logic_error_std;
struct DialogCommand;

struct BombViewCamera {
    s32 field_0;
    u8 unknown_4[0x394];
    s32 field_398;
};
static_assert(sizeof(BombViewCamera) == 0x39C);
struct LocaleNodePool {
    u8 unknown_0[0x28];
    Ref<Object_3> field_28;
    u32 field_2C;
    u8 unknown_30[0x4];
    s32 field_34;
};
static_assert(sizeof(LocaleNodePool) == 0x38);
struct Object_3 {
    Ref<Object_4> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_5 {
    u32 field_0;
    u8 unknown_4[0x18];
    u32 field_1C;
};
static_assert(sizeof(Object_5) == 0x20);
struct Object_4 {
    u8 unknown_0[0x18];
    Object_5 field_18;
    u8 unknown_38[0x77C8];
    u16 field_7800;
    u8 unknown_7802[0x2];
};
static_assert(sizeof(Object_4) == 0x7804);
struct Object_6 {
    float field_0;
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct ContentPackageList {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(ContentPackageList) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_10 {
    u8 items_0[1];
    u8 unknown_1[0x11];
    u8 items_12[1];
    u8 unknown_13[0x1];
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct GunBase {
    u8 unknown_0[0x370];
    float field_370;
};
static_assert(sizeof(GunBase) == 0x374);
struct Out_of_range_std {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    u32 field_24;
};
static_assert(sizeof(Out_of_range_std) == 0x28);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_17 {
    u8 unknown_0[0x20];
    u32 field_20;
};
static_assert(sizeof(Object_17) == 0x24);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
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
struct DialogCommand {
    s32 kind;
};
static_assert(sizeof(DialogCommand) == 0x4);
#pragma pack(pop)
}
