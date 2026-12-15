// xscenebdc9b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebdc9b0e {
#pragma pack(push, 1)
struct Object_3;
struct Object_4;
struct VFS;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct VfsExtensionPrefixPair;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct VfsNameProbeVisitor;
struct Path;
struct VfsEnumerationVisitor;

struct Object_3 {
    Ref<Object_12> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct VFS {
    u8 unknown_0[0xC];
    String field_C;
    s32 field_14;
    u8 unknown_18[0x30];
    Object_3 field_48;
    u8 unknown_50[0x28];
    u8 field_78;
    u8 field_79;
    u8 unknown_7A[0x2];
    Object_4 field_7C;
    u8 unknown_84[0x4];
    Ref<Object_6> field_88;
};
static_assert(sizeof(VFS) == 0x8C);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_8) == 0xC);
struct VfsExtensionPrefixPair {
    s32 field_0;
    s32 field_4;
    String field_8;
};
static_assert(sizeof(VfsExtensionPrefixPair) == 0x10);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    Ref<char> sizedStoragePool_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct VfsNameProbeVisitor {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    String field_8;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(VfsNameProbeVisitor) == 0x18);
struct Path {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Path) == 0x4);
struct VfsEnumerationVisitor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VfsEnumerationVisitor) == 0x4);
#pragma pack(pop)
}
