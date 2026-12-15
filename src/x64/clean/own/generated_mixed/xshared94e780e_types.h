// xshared94e780e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared94e780e {
#pragma pack(push, 1)
struct IIterator_V__TOrderedMapElement_PBDVZString_iostdnet;
struct TOrderedMap_PBDVZString_iostdnet;
struct Object_3;
struct Object_4;
struct IHashable_iostdnet;
struct ZMemoryPooledObject_iostdnet;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Win32FileWriter;
struct SceneTextChunkList;
struct Object_14;
struct Object_15;
struct Object_16;
struct UnitGameObject;

struct IIterator_V__TOrderedMapElement_PBDVZString_iostdnet {
    s32 field_0;
    s32 field_4;
    Ref<TOrderedMap_PBDVZString_iostdnet> tOrderedMap_PBDVZString_iostdnet_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(IIterator_V__TOrderedMapElement_PBDVZString_iostdnet) == 0x14);
struct TOrderedMap_PBDVZString_iostdnet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TOrderedMap_PBDVZString_iostdnet) == 0x4);
struct Object_3 {
    s32 field_0;
    IIterator_V__TOrderedMapElement_PBDVZString_iostdnet field_4;
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct IHashable_iostdnet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(IHashable_iostdnet) == 0x4);
struct ZMemoryPooledObject_iostdnet {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(ZMemoryPooledObject_iostdnet) == 0xC);
struct Object_7 {
    s32 field_0;
    IIterator_V__TOrderedMapElement_PBDVZString_iostdnet field_4;
};
static_assert(sizeof(Object_7) == 0x18);
struct Object_8 {
    s32 field_0;
    IIterator_V__TOrderedMapElement_PBDVZString_iostdnet field_4;
};
static_assert(sizeof(Object_8) == 0x18);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    s32 field_0;
    IIterator_V__TOrderedMapElement_PBDVZString_iostdnet field_4;
};
static_assert(sizeof(Object_11) == 0x18);
struct Win32FileWriter {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Win32FileWriter) == 0x18);
struct SceneTextChunkList {
    s32 field_0;
    u8 unknown_4[0x804];
    Ref<Object_14> field_808;
};
static_assert(sizeof(SceneTextChunkList) == 0x80C);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x128];
    s32 field_128;
};
static_assert(sizeof(Object_15) == 0x12C);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_16) == 0x30);
struct UnitGameObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGameObject) == 0x4);
#pragma pack(pop)
}
