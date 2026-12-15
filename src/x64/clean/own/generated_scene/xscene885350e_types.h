// xscene885350e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene885350e {
#pragma pack(push, 1)
struct VfsFileBlockScope;
struct VFS;
struct Vfs;
struct Object_5;
struct Object_6;
struct Object_7;
struct MemoryBacking;
struct GameSettings;
struct Object_10;
struct SizedStoragePool;
struct Object_13;
struct SceneTokenizer;

struct VfsFileBlockScope {
    s32 vptr;
    s32 savedDepth;
};
static_assert(sizeof(VfsFileBlockScope) == 0x8);
struct VFS {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(VFS) == 0x18);
struct Vfs {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vfs) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    float field_0;
    float field_4;
    String field_8;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    float field_0;
    float field_4;
    String field_8;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_7) == 0x14);
struct MemoryBacking {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(MemoryBacking) == 0x10);
struct GameSettings {
    u8 unknown_0[0x4];
    s32 width;
};
static_assert(sizeof(GameSettings) == 0x8);
struct Object_10 {
    u8 items_0[32];
};
static_assert(sizeof(Object_10) == 0x20);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_13 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_13) == 0x8);
struct SceneTokenizer {
    u8 unknown_0[0x4];
    u8 reported;
    u8 items_5[5];
    u8 unknown_A[0x3FB];
    u32 field_405;
    u8 unknown_409[0x3FC];
    u8 field_805;
    u8 field_806;
    u8 field_807;
    u8 field_808;
    u8 field_809;
    u8 field_80A;
    u8 unknown_80B[0xD];
    s32 field_818;
    s32 field_81C;
    u8 unknown_820[0xC];
    Ref<u8> field_82C;
    s32 field_830;
    s32 field_834;
};
static_assert(sizeof(SceneTokenizer) == 0x838);
#pragma pack(pop)
}
