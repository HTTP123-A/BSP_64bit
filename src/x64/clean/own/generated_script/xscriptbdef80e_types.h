// xscriptbdef80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptbdef80e {
#pragma pack(push, 1)
struct VfsManager;
struct SizedStoragePool;
struct FileType;
struct Object_5;

struct VfsManager {
    u8 unknown_0[0x48];
    Ref<String> field_48;
    s32 field_4C;
};
static_assert(sizeof(VfsManager) == 0x50);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct FileType {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(FileType) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
#pragma pack(pop)
}
