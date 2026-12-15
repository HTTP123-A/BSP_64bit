// xshared94d9f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared94d9f0e {
#pragma pack(push, 1)
struct Object_1;
struct TOrderedMapElement_PBDVZString_iostdnet;
struct ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
struct Object_5;
struct ZMemoryPooledObject_iostdnet;
struct TOrderedMap_PBDVZString_iostdnet;
struct IIterator_V__TOrderedMapElement_PBDVZString_iostdnet;
struct Object_8;
struct Object_9;
struct TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct TOrderedMapElement_PBDVZString_iostdnet {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(TOrderedMapElement_PBDVZString_iostdnet) == 0xC);
struct ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet {
    s32 field_0;
    Ref<ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet> zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4;
    Ref<ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet> zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_8;
    s32 field_C;
    TOrderedMapElement_PBDVZString_iostdnet field_10;
};
static_assert(sizeof(ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x1C);
struct Object_5 {
    s32 field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct ZMemoryPooledObject_iostdnet {
    s32 field_0;
    u8 unknown_4[0xC];
    Object_5 field_10;
};
static_assert(sizeof(ZMemoryPooledObject_iostdnet) == 0x14);
struct TOrderedMap_PBDVZString_iostdnet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TOrderedMap_PBDVZString_iostdnet) == 0x4);
struct IIterator_V__TOrderedMapElement_PBDVZString_iostdnet {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_1> field_10;
};
static_assert(sizeof(IIterator_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x14);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    Ref<IIterator_V__TOrderedMapElement_PBDVZString_iostdnet> iIterator_V__TOrderedMapElement_PBDVZString_iostdnet_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet> zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet {
    u8 unknown_0[0x4];
    Ref<Ref<ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet>> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_14>> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
    u8 unknown_C[0x8];
    u32 field_14;
};
static_assert(sizeof(Object_14) == 0x18);
struct Object_15 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    Ref<Object_1> field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    Ref<Object_1> field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct Object_17 {
    u8 unknown_0[0x8];
    Ref<Object_18> field_8;
    Ref<Object_14> field_C;
    Ref<Object_11> field_10;
};
static_assert(sizeof(Object_17) == 0x14);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
#pragma pack(pop)
}
