// xscenebd9f50_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebd9f50 {
#pragma pack(push, 1)
struct VFS;
struct FrameJobOwner;
struct MemoryStream;
struct Object_4;
struct Object_5;
struct FileStore;
struct Object_7;
struct Object_9;

struct VFS {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(VFS) == 0x8);
struct FrameJobOwner {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    u8 unknown_8[0x8];
    Ref<Ref<Object_9>> field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(FrameJobOwner) == 0x1C);
struct MemoryStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MemoryStream) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct FileStore {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(FileStore) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
#pragma pack(pop)
}
