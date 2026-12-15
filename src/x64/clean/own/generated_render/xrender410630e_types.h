// xrender410630e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrender410630e {
#pragma pack(push, 1)
struct RenderEntryArray;
struct CriticalSection;
struct RenderEntryCache;
struct StructuredReader;
struct Object_5;
struct CausticsTextureSource;
struct ArchiveReaderRef;
struct Object_8;
struct Object_9;
struct Object_10;

struct RenderEntryArray {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RenderEntryArray) == 0xC);
struct CriticalSection {
    s32 field_0;
};
static_assert(sizeof(CriticalSection) == 0x4);
struct RenderEntryCache {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    CriticalSection field_10;
};
static_assert(sizeof(RenderEntryCache) == 0x14);
struct StructuredReader {
    Ref<Object_8> field_0;
};
static_assert(sizeof(StructuredReader) == 0x4);
struct Object_5 {
    s32 field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct CausticsTextureSource {
    u8 unknown_0[0x8];
    s32 shoreWaveTextureSource1;
    float shoreWaveTextureSource2;
    u8 unknown_10[0x4];
    u32 field_14;
};
static_assert(sizeof(CausticsTextureSource) == 0x18);
struct ArchiveReaderRef {
    s32 field_0;
    Ref<s32> field_4;
    Ref<Object_9> field_8;
};
static_assert(sizeof(ArchiveReaderRef) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
#pragma pack(pop)
}
