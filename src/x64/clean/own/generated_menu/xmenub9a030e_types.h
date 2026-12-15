// xmenub9a030e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenub9a030e {
#pragma pack(push, 1)
struct Object_2;
struct SystemParameters;
struct TaggedLeaf;
struct StringBuilder;
struct RandomThreads;
struct RandomState;
struct FileBlock;
struct Object_9;
struct Object_10;
struct Object_11;
struct FileBlockScope;
struct DebugFeatureOwner;
struct Object_14;
struct Object_16;
struct Win32Platform;
struct VFS;

struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct SystemParameters {
    u8 unknown_0[0x3BC];
    Object_2 field_3BC;
    Object_2 field_3CC;
    u8 unknown_3DC[0x1F4];
    Object_2 field_5D0;
    Object_2 field_5E0;
    float field_5F0;
};
static_assert(sizeof(SystemParameters) == 0x5F4);
struct TaggedLeaf {
    u8 unknown_0[0xBC];
    s32 field_BC;
};
static_assert(sizeof(TaggedLeaf) == 0xC0);
struct StringBuilder {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(StringBuilder) == 0x8);
struct RandomThreads {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RandomThreads) == 0x4);
struct RandomState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RandomState) == 0x4);
struct FileBlock {
    u8 unknown_0[0x14];
    String field_14;
};
static_assert(sizeof(FileBlock) == 0x1C);
struct Object_9 {
    Ref<Object_10> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 items_0[8];
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct FileBlockScope {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    String field_14;
};
static_assert(sizeof(FileBlockScope) == 0x1C);
struct DebugFeatureOwner {
    u8 unknown_0[0x30];
    Ref<String> field_30;
};
static_assert(sizeof(DebugFeatureOwner) == 0x34);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Win32Platform {
    s32 field_0;
    u8 unknown_4[0x8];
    u8 loopFinished;
    u8 field_D;
    u8 unknown_E[0x22];
    s32 field_30;
    u8 unknown_34[0xC];
    u8 field_40;
    u8 field_41;
    u8 field_42;
    u8 field_43;
    u8 field_44;
    u8 unknown_45[0x3];
    s32 field_48;
    u8 unknown_4C[0x124];
    u8 field_170;
    u8 unknown_171[0x3];
    Object_16 field_174;
    u8 field_180;
    u8 field_181;
    u8 unknown_182[0x2];
};
static_assert(sizeof(Win32Platform) == 0x184);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
