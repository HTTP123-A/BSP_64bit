// xscenebd9200e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebd9200e {
#pragma pack(push, 1)
struct VfsProviderManager;
struct FileManager;
struct BSP;
struct Object_5;
struct Object_6;
struct Object_7;
struct VFS;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_15;
struct Object_14;
struct Object_16;
struct Object_17;
struct Object_19;
struct Object_18;
struct Object_20;
struct Object_21;
struct VfsNameProbeVisitor;
struct Object_24;
struct Object_25;

struct VfsProviderManager {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(VfsProviderManager) == 0x24);
struct FileManager {
    u8 unknown_0[0x88];
    s32 field_88;
};
static_assert(sizeof(FileManager) == 0x8C);
struct BSP {
    u8 unknown_0[0x90];
    s32 field_90;
};
static_assert(sizeof(BSP) == 0x94);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct VFS {
    Ref<Object_6> field_0;
    Ref<Object_11> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x18];
    Object_5 field_30;
    u8 unknown_38[0x4];
    Object_6 field_3C;
    u8 unknown_44[0x1C];
    Object_7 field_60;
};
static_assert(sizeof(VFS) == 0x68);
struct Object_8 {
    u8 unknown_0[0x8];
    Ref<Object_24> field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    Ref<Object_11> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    Ref<Object_14> field_18;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_11) == 0x20);
struct Object_12 {
    Ref<Object_12> field_0;
    u8 unknown_4[0x4];
    Ref<Object_25> field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_15 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_14 {
    u8 unknown_0[0x8];
    Object_15 field_8;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_16 {
    Ref<Object_7> field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_18 {
    Ref<Object_18> field_0;
    u8 unknown_4[0xC];
    Object_19 field_10;
};
static_assert(sizeof(Object_18) == 0x18);
struct Object_20 {
    Ref<Object_20> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct VfsNameProbeVisitor {
    s32 field_0;
    u8 unknown_4[0x4];
    String field_8;
};
static_assert(sizeof(VfsNameProbeVisitor) == 0x10);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
#pragma pack(pop)
}
