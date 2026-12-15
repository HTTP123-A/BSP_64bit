// xshared94e2a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared94e2a0e {
#pragma pack(push, 1)
struct TOrderedMap_PBDVZString_iostdnet;
struct ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
struct Object_4;
struct Object_3;
struct Object_5;
struct Object_6;
struct TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
struct Object_8;
struct IIterator_V__TOrderedMapElement_PBDVZString_iostdnet;
struct ZMemoryPooledObject_iostdnet;
struct Object_11;
struct ZIterator___TOrderedMap_PBDVZString_iostdnet;
struct Object_13;

struct TOrderedMap_PBDVZString_iostdnet {
    s32 field_0;
};
static_assert(sizeof(TOrderedMap_PBDVZString_iostdnet) == 0x4);
struct ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet {
    u8 unknown_0[0x8];
    Ref<Object_3> field_8;
    Ref<Object_3> field_C;
};
static_assert(sizeof(ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x10);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_3 {
    Ref<Object_3> items_0[4];
    Object_4 field_10;
};
static_assert(sizeof(Object_3) == 0x1C);
struct Object_5 {
    u8 unknown_0[0x8];
    Ref<Object_6> field_8;
    Ref<Object_3> field_C;
    Ref<Object_3> field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct IIterator_V__TOrderedMapElement_PBDVZString_iostdnet {
    u8 unknown_0[0x4];
    ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet field_4;
};
static_assert(sizeof(IIterator_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x14);
struct ZMemoryPooledObject_iostdnet {
    s32 field_0;
    ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet field_4;
};
static_assert(sizeof(ZMemoryPooledObject_iostdnet) == 0x14);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct ZIterator___TOrderedMap_PBDVZString_iostdnet {
    s32 field_0;
    ZMemoryPooledObject_iostdnet field_4;
};
static_assert(sizeof(ZIterator___TOrderedMap_PBDVZString_iostdnet) == 0x18);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
#pragma pack(pop)
}
