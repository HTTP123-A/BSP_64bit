// xscenebbc320e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebbc320e {
#pragma pack(push, 1)
struct RawInflateStream;
struct Object_2;
struct Atmosphere;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct GeneratedModel;
struct Event;
struct Object_10;
struct StdioFileStream;
struct Object_12;
struct Object_13;
struct ArchiveTextWriter;
struct VFS;
struct Object_17;
struct Object_18;

struct RawInflateStream {
    s32 field_0;
    u8 unknown_4[0x8];
    Ref<Object_2> field_C;
    u8 unknown_10[0xC];
    Ref<s32> field_1C;
    Ref<s32> field_20;
    u8 unknown_24[0x4];
    s32 field_28;
};
static_assert(sizeof(RawInflateStream) == 0x2C);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Atmosphere {
    s32 source0c;
    u8 unknown_4[0x8];
    Ref<Object_4> skyBox18;
    Ref<Object_6> field_10;
    u8 unknown_14[0x4];
    Ref<Object_5> field_18;
    u8 unknown_1C[0x20];
    Ref<Object_7> field_3C;
};
static_assert(sizeof(Atmosphere) == 0x40);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct GeneratedModel {
    s32 vtable;
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Event {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Event) == 0x4);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct StdioFileStream {
    s32 vtable;
    Ref<ArchiveTextWriter> archiveTextWriter_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(StdioFileStream) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct ArchiveTextWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveTextWriter) == 0x4);
struct VFS {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(VFS) == 0x8);
struct Object_17 {
    u8 unknown_0[0x8];
    Ref<Object_18> field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
