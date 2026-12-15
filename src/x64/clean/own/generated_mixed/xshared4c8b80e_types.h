// xshared4c8b80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared4c8b80e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct LocalisedEntry;
struct GamePointerBlocks;
struct Object_7;
struct PooledStringList;
struct Object_9;
struct SizedStoragePool;
struct Object_12;
struct EnumTable;
struct Object_13;
struct Object_14;
struct Object_15;
struct CG;
struct ReferencePointerVector;
struct ReferencePointerRange;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    Ref<Object_1> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_1> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct LocalisedEntry {
    s32 flag00;
    s32 field_4;
    s32 length;
    String text;
    u8 field_14;
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(LocalisedEntry) == 0x18);
struct GamePointerBlocks {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GamePointerBlocks) == 0x4);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct PooledStringList {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    s32 field_8;
};
static_assert(sizeof(PooledStringList) == 0xC);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    s32 field_8;
    Ref<SizedStoragePool> sizedStoragePool_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_12 {
    Ref<String> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct EnumTable {
    u8 unknown_0[0x4];
    s32 field_4;
    Object_12 field_8;
};
static_assert(sizeof(EnumTable) == 0x10);
struct Object_13 {
    u8 unknown_0[0x500];
    u16 items_500[1];
    u8 unknown_502[0x7E];
    u16 field_580;
    u8 unknown_582[0x2];
};
static_assert(sizeof(Object_13) == 0x584);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_15) == 0x20);
struct CG {
    s32 vtable;
};
static_assert(sizeof(CG) == 0x4);
struct ReferencePointerVector {
    u8 unknown_0[0x4];
    Ref<ReferencePointerRange> referencePointerRange_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(ReferencePointerVector) == 0x10);
struct ReferencePointerRange {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReferencePointerRange) == 0x4);
#pragma pack(pop)
}
