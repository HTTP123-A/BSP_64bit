// xscenebe9f00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebe9f00e {
#pragma pack(push, 1)
struct Object_2;
struct StructuredReader;
struct StructuredNodeHandle;
struct StructuredNode;
struct Object_7;
struct StreamReader;
struct Object_8;
struct VFS;
struct ProviderName;
struct Path;
struct Object_14;
struct Object_13;
struct Object_12;
struct MemoryStream;
struct Object_16;

struct Object_2 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_2) == 0x54);
struct StructuredReader {
    u8 unknown_0[0x10];
    Object_2 field_10;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
};
static_assert(sizeof(StructuredReader) == 0x70);
struct StructuredNodeHandle {
    Ref<StructuredNode> structuredNode_0;
};
static_assert(sizeof(StructuredNodeHandle) == 0x4);
struct StructuredNode {
    s32 streams;
    s32 strings;
    Ref<StreamReader> streamReader_8;
    s32 field_C;
    String field_10;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(StructuredNode) == 0x24);
struct Object_7 {
    String items_0[1];
    u8 unknown_8[0x48];
    s32 field_50;
};
static_assert(sizeof(Object_7) == 0x54);
struct StreamReader {
    u8 unknown_0[0x10];
    Object_7 field_10;
};
static_assert(sizeof(StreamReader) == 0x64);
struct Object_8 {
    s32 field_0;
    Ref<StructuredNode> structuredNode_4;
    String field_8;
};
static_assert(sizeof(Object_8) == 0x10);
struct VFS {
    s32 field_0;
};
static_assert(sizeof(VFS) == 0x4);
struct ProviderName {
    u32 field_0;
};
static_assert(sizeof(ProviderName) == 0x4);
struct Path {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Path) == 0x4);
struct Object_14 {
    u8 field_0;
};
static_assert(sizeof(Object_14) == 0x1);
struct Object_13 {
    u8 field_0;
    Object_14 field_1;
};
static_assert(sizeof(Object_13) == 0x2);
struct Object_12 {
    u8 unknown_0[0x1];
    Object_13 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_12) == 0x4);
struct MemoryStream {
    u8 unknown_0[0x8];
    Ref<Object_16> imports;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(MemoryStream) == 0x14);
struct Object_16 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
#pragma pack(pop)
}
