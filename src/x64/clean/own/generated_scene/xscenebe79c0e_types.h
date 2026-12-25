// xscenebe79c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebe79c0e {
#pragma pack(push, 1)
struct BSP;
struct FileStoreResidentTree;
struct FileStorePendingTree;
struct FileStore;
struct Stream;
struct Object_6;
struct Object_7;
struct FileStoreFactory;
struct Object_16;

struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct FileStoreResidentTree {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(FileStoreResidentTree) == 0xC);
struct FileStorePendingTree {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(FileStorePendingTree) == 0xC);
struct FileStore {
    s32 field_0;
    u8 unknown_4[0x10];
    FileStoreResidentTree field_14;
    FileStorePendingTree field_20;
};
static_assert(sizeof(FileStore) == 0x2C);
struct Stream {
    u8 unknown_0[0x4];
    u32 actual;
};
static_assert(sizeof(Stream) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<FileStore> fileStore_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct FileStoreFactory {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(FileStoreFactory) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
#pragma pack(pop)
}
