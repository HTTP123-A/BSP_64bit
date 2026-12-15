// xsound93f790_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound93f790 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct TPair_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
struct UnitGunneryCategoryHeader;
struct UnitGameObject;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    float items_0[1];
    float items_4[1];
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Object_6 field_4;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_7 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    float field_0;
    u8 unknown_4[0x8];
    float field_C;
    u8 unknown_10[0x8];
    float field_18;
    u8 unknown_1C[0x14];
    u32 field_30;
};
static_assert(sizeof(Object_8) == 0x34);
struct Object_9 {
    float field_0;
    u8 unknown_4[0x8];
    float field_C;
    u8 unknown_10[0x20];
    u32 field_30;
};
static_assert(sizeof(Object_9) == 0x34);
struct Object_10 {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    float field_0;
    float field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct TPair_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet {
    s32 field_0;
};
static_assert(sizeof(TPair_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x4);
struct UnitGunneryCategoryHeader {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(UnitGunneryCategoryHeader) == 0xC);
struct UnitGameObject {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(UnitGameObject) == 0x8);
#pragma pack(pop)
}
