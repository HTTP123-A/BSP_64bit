// xsceneb75820e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneb75820e {
#pragma pack(push, 1)
struct Optimized3dNodeAnimator;
struct Object_2;
struct TypeId;
struct PostprocessNodeTracks;
struct PostprocessItemPointers;
struct Object_5;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_14;
struct FloatArray;
struct AnimationRegistry;
struct SizedStoragePool;
struct ResourceDumpEntries;
struct Object_19;
struct ResourceCachePair;
struct ResourceParserEntry;
struct ResourceNameTree;

struct Optimized3dNodeAnimator {
    s32 field_0;
    s32 field_4;
    Ref<TypeId> typeId_8;
    s32 field_C;
};
static_assert(sizeof(Optimized3dNodeAnimator) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct TypeId {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TypeId) == 0x4);
struct PostprocessNodeTracks {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PostprocessNodeTracks) == 0xC);
struct PostprocessItemPointers {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PostprocessItemPointers) == 0xC);
struct Object_5 {
    s32 field_0;
    PostprocessItemPointers field_4;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_7 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_9> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 items_0[1];
};
static_assert(sizeof(Object_9) == 0x1);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    Ref<Object_12> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 items_0[1];
};
static_assert(sizeof(Object_12) == 0x1);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<char> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct FloatArray {
    s32 field_0;
};
static_assert(sizeof(FloatArray) == 0x4);
struct AnimationRegistry {
    s32 field_0;
    s32 field_4;
    Object_14 field_8;
    FloatArray field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(AnimationRegistry) == 0x20);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct ResourceDumpEntries {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ResourceDumpEntries) == 0xC);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct ResourceCachePair {
    s32 field_0;
    Ref<char> field_4;
    s32 field_8;
};
static_assert(sizeof(ResourceCachePair) == 0xC);
struct ResourceParserEntry {
    s32 field_0;
    Ref<char> field_4;
    s32 field_8;
};
static_assert(sizeof(ResourceParserEntry) == 0xC);
struct ResourceNameTree {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ResourceNameTree) == 0x4);
#pragma pack(pop)
}
