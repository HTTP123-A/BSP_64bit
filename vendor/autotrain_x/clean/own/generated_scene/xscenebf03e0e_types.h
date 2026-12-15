// xscenebf03e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebf03e0e {
#pragma pack(push, 1)
struct StreamReader;
struct Object_2;
struct ResourceReaderBuffer;
struct Object_4;
struct StreamWriterChunkStack;
struct StreamWriter;
struct Object_8;
struct StreamWriterChunk;
struct Object_10;
struct StringTableRows;
struct Object_12;
struct Object_13;
struct Substream;
struct Object_15;
struct Object_16;
struct Object_17;

struct StreamReader {
    Ref<Object_2> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(StreamReader) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct ResourceReaderBuffer {
    Ref<Object_4> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ResourceReaderBuffer) == 0xC);
struct Object_4 {
    u8 items_0[12];
};
static_assert(sizeof(Object_4) == 0xC);
struct StreamWriterChunkStack {
    Ref<Object_8> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(StreamWriterChunkStack) == 0xC);
struct StreamWriter {
    Ref<Object_16> field_0;
    StreamWriterChunkStack field_4;
};
static_assert(sizeof(StreamWriter) == 0x10);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct StreamWriterChunk {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamWriterChunk) == 0x4);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct StringTableRows {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(StringTableRows) == 0xC);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Substream {
    u8 unknown_0[0x8];
    Ref<Object_17> field_8;
    u8 unknown_C[0x4];
    u32 field_10;
    s32 field_14;
    u8 unknown_18[0x8];
    u32 field_20;
    s32 field_24;
};
static_assert(sizeof(Substream) == 0x28);
struct Object_15 {
    s32 field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
#pragma pack(pop)
}
