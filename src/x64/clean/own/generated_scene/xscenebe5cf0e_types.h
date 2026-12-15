// xscenebe5cf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebe5cf0e {
#pragma pack(push, 1)
struct BSP;
struct Object_3;
struct CopyNativeFileStoreResidentPair_2;
struct FileStore;
struct Object_6;
struct Object_7;
struct FileStoreResidentIterator;
struct Object_10;
struct Object_9;
struct FileStoreResidentTree;
struct FileStorePayload;
struct Object_12;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;

struct BSP {
    s32 model;
    s32 order;
    Ref<String> field_8;
};
static_assert(sizeof(BSP) == 0xC);
struct Object_3 {
    Ref<String> field_0;
    Ref<String> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct CopyNativeFileStoreResidentPair_2 {
    Ref<FileStore> fileStore_0;
    Ref<Object_15> field_4;
    Ref<String> field_8;
};
static_assert(sizeof(CopyNativeFileStoreResidentPair_2) == 0xC);
struct FileStore {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    u8 unknown_8[0x10];
    Ref<Object_9> field_18;
    s32 field_1C;
    BSP field_20;
};
static_assert(sizeof(FileStore) == 0x2C);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct FileStoreResidentIterator {
    Ref<FileStore> fileStore_0;
    Ref<Object_9> field_4;
    u8 unknown_8[0x4];
    Ref<Object_9> field_C;
};
static_assert(sizeof(FileStoreResidentIterator) == 0x10);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_9 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x8];
    Object_10 field_C;
};
static_assert(sizeof(Object_9) == 0x14);
struct FileStoreResidentTree {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStoreResidentTree) == 0x4);
struct FileStorePayload {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStorePayload) == 0x4);
struct Object_12 {
    Ref<Object_12> field_0;
    u8 unknown_4[0x4];
    Ref<Object_12> field_8;
    FileStorePayload field_C;
    u8 unknown_10[0x9];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_12) == 0x1C);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_15> field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    Ref<Object_16> field_14;
};
static_assert(sizeof(Object_15) == 0x18);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_17) == 0x18);
#pragma pack(pop)
}
