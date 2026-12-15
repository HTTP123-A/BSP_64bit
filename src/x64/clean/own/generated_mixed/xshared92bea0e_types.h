// xshared92bea0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared92bea0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct SpawnManager;
struct Object_6;
struct IIterator_VZString_iostdnet;
struct IIterator_V__TOrderedMapElement_PBDVZString_iostdnet;
struct IHashable_iostdnet;
struct TOrderedMapElement_PBDVZString_iostdnet;
struct ZMemoryPooledObject_iostdnet;
struct TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
struct Object_13;

struct Object_1 {
    u8 unknown_0[0x370];
    s32 field_370;
};
static_assert(sizeof(Object_1) == 0x374);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_2) == 0x20);
struct Object_3 {
    u8 unknown_0[0x38];
    float field_38;
};
static_assert(sizeof(Object_3) == 0x3C);
struct Object_4 {
    u8 unknown_0[0x34];
    float field_34;
};
static_assert(sizeof(Object_4) == 0x38);
struct SpawnManager {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(SpawnManager) == 0x8);
struct Object_6 {
    Ref<Object_6> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct IIterator_VZString_iostdnet {
    s32 field_0;
};
static_assert(sizeof(IIterator_VZString_iostdnet) == 0x4);
struct IIterator_V__TOrderedMapElement_PBDVZString_iostdnet {
    s32 field_0;
};
static_assert(sizeof(IIterator_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x4);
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
struct ZMemoryPooledObject_iostdnet {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(ZMemoryPooledObject_iostdnet) == 0x8);
struct TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x10);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
#pragma pack(pop)
}
