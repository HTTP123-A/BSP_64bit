// xsharedbbc4e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbbc4e0e {
#pragma pack(push, 1)
struct ProceduralFactorySlot;
struct Object_2;
struct ProceduralFactoryTable;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct RefCountedRecord;
struct RefCountedBase;
struct SingletonLifetime;
struct Object_12;
struct GameAllocator;
struct Object_13;

struct ProceduralFactorySlot {
    Ref<Object_2> field_0;
};
static_assert(sizeof(ProceduralFactorySlot) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct ProceduralFactoryTable {
    Ref<Object_7> field_0;
    Ref<Object_6> field_4;
    Ref<Object_5> field_8;
    Ref<Object_4> field_C;
};
static_assert(sizeof(ProceduralFactoryTable) == 0x10);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct RefCountedRecord {
    s32 slot08;
};
static_assert(sizeof(RefCountedRecord) == 0x4);
struct RefCountedBase {
    s32 field_0;
};
static_assert(sizeof(RefCountedBase) == 0x4);
struct SingletonLifetime {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    u8 unknown_8[0x8];
    Ref<Object_13> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_12 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_12) == 0x1C);
struct GameAllocator {
    s32 items_0[4096];
    u8 unknown_4000[0x1FC000];
    s32 items_200000[129];
    s32 items_200204[132];
    u8 items_200414[4096];
    u8 unknown_201414[0x988680];
    s32 field_B89A94;
    Object_12 field_B89A98;
};
static_assert(sizeof(GameAllocator) == 0xB89AB4);
struct Object_13 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_13) == 0x1C);
#pragma pack(pop)
}
