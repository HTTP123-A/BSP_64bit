// xscenebe40b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebe40b0e {
#pragma pack(push, 1)
struct MemoryStream;
struct Object_2;
struct Object_3;
struct Object_4;
struct VFS;
struct Object_6;
struct Object_7;
struct Object_9;
struct FileStoreFactory;
struct BSP;
struct Object_12;
struct Object_13;
struct FileStorePendingIterator;
struct FileStore;
struct Object_16;
struct Object_17;
struct Object_18;

struct MemoryStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MemoryStream) == 0x4);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    float field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
};
static_assert(sizeof(Object_4) == 0x4);
struct VFS {
    Ref<Object_6> field_0;
};
static_assert(sizeof(VFS) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct FileStoreFactory {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(FileStoreFactory) == 0xC);
struct BSP {
    u8 unknown_0[0x4];
    Ref<Object_13> order;
};
static_assert(sizeof(BSP) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x5];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_13) == 0x1C);
struct FileStorePendingIterator {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<s32> field_10;
};
static_assert(sizeof(FileStorePendingIterator) == 0x14);
struct FileStore {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(FileStore) == 0x1C);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
