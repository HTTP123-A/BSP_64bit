// xshared94cf80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared94cf80e {
#pragma pack(push, 1)
struct IHashable_iostdnet;
struct TOrderedMapElement_PBDVZString_iostdnet;
struct Object_3;
struct ZMemoryPooledObject_iostdnet;
struct Object_5;
struct ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
struct Object_7;
struct TPair_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;

struct IHashable_iostdnet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(IHashable_iostdnet) == 0x4);
struct TOrderedMapElement_PBDVZString_iostdnet {
    s32 field_0;
    s32 field_4;
    IHashable_iostdnet field_8;
};
static_assert(sizeof(TOrderedMapElement_PBDVZString_iostdnet) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct ZMemoryPooledObject_iostdnet {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    Ref<Object_5> field_10;
};
static_assert(sizeof(ZMemoryPooledObject_iostdnet) == 0x14);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct TPair_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(TPair_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x8);
struct Object_9 {
    s32 field_0;
    Ref<Object_11> field_4;
    Ref<Object_12> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    u8 unknown_C[0x8];
    u32 field_14;
};
static_assert(sizeof(Object_11) == 0x18);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_11>> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet {
    s32 field_0;
    Ref<s32> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    Ref<Object_14> items_0[1];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    Ref<Object_17> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    Ref<Object_17> items_0[1];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
#pragma pack(pop)
}
