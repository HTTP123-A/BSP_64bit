// xscene8f5670e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8f5670e {
#pragma pack(push, 1)
struct PropertyLibraryMap;
struct PropertyTreeLibrary;
struct SceneNameHash;
struct CPropTreeLibrary;
struct CEnum;
struct SizedStoragePool;
struct Object_9;
struct SceneTokenizer;
struct Object_10;
struct Object_11;
struct CString;
struct SceneEnum;
struct ScenePropertyBag;
struct EnumTable;

struct PropertyLibraryMap {
    s32 field_0;
};
static_assert(sizeof(PropertyLibraryMap) == 0x4);
struct PropertyTreeLibrary {
    s32 field_0;
    PropertyLibraryMap field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(PropertyTreeLibrary) == 0x10);
struct SceneNameHash {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNameHash) == 0x4);
struct CPropTreeLibrary {
    u8 unknown_0[0x4];
    SceneNameHash field_4;
};
static_assert(sizeof(CPropTreeLibrary) == 0x8);
struct CEnum {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CEnum) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_9 {
    u8 field_0;
};
static_assert(sizeof(Object_9) == 0x1);
struct SceneTokenizer {
    u8 unknown_0[0x4];
    u8 reported;
    Object_9 field_5;
    u8 unknown_6[0x804];
    u8 field_80A;
    u8 unknown_80B[0x1];
};
static_assert(sizeof(SceneTokenizer) == 0x80C);
struct Object_10 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_11) == 0x8);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct SceneEnum {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneEnum) == 0x4);
struct ScenePropertyBag {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0xFC];
    s32 field_10C;
    s32 field_110;
};
static_assert(sizeof(ScenePropertyBag) == 0x114);
struct EnumTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EnumTable) == 0x4);
#pragma pack(pop)
}
