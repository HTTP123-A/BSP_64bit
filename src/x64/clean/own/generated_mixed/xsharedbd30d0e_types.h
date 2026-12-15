// xsharedbd30d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbd30d0e {
#pragma pack(push, 1)
struct RefCounted;
struct TaggedValue;
struct Object_3;
struct FileBlock;
struct Object_6;
struct Object_7;
struct AllocationStats;
struct WindowPlatformBase;
struct Object_10;
struct FrameJobPool;
struct VFS;

struct RefCounted {
    s32 refCount;
};
static_assert(sizeof(RefCounted) == 0x4);
struct TaggedValue {
    s32 tag;
    s32 value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct FileBlock {
    s32 words;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    String field_14;
};
static_assert(sizeof(FileBlock) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_6) == 0x20);
struct Object_7 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_7) == 0x20);
struct AllocationStats {
    s32 vtable;
    s32 budget;
    s32 startupAllocated;
};
static_assert(sizeof(AllocationStats) == 0xC);
struct WindowPlatformBase {
    s32 field_0;
    String field_4;
    u8 field_C;
    u8 field_D;
    u8 unknown_E[0x2];
    float field_10;
    u8 field_14;
    u8 unknown_15[0x3];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(WindowPlatformBase) == 0x30);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct FrameJobPool {
    s32 field_0;
};
static_assert(sizeof(FrameJobPool) == 0x4);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
