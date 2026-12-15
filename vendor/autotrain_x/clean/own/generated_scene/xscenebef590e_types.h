// xscenebef590e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebef590e {
#pragma pack(push, 1)
struct MemoryStream;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Stream;
struct MemoryBacking;
struct StreamWrapper;
struct Object_9;
struct StreamWriter;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;

struct MemoryStream {
    u32 table;
    s32 retainedMemory;
    Ref<Object_4> imports;
    s32 field_C;
    Ref<Object_3> field_10;
};
static_assert(sizeof(MemoryStream) == 0x14);
struct Object_2 {
    s32 field_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    s32 field_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 items_0[1];
    u8 unknown_1[0x3];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    Ref<MemoryStream> memoryStream_8;
    Ref<void> field_C;
    Ref<Object_4> field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Stream {
    u8 unknown_0[0x8];
    Ref<MemoryStream> offset;
};
static_assert(sizeof(Stream) == 0xC);
struct MemoryBacking {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MemoryBacking) == 0x4);
struct StreamWrapper {
    Ref<Object_14> field_0;
};
static_assert(sizeof(StreamWrapper) == 0x4);
struct Object_9 {
    s32 field_0;
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct StreamWriter {
    Ref<Object_15> field_0;
};
static_assert(sizeof(StreamWriter) == 0x4);
struct Object_11 {
    s32 field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    s32 field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
#pragma pack(pop)
}
