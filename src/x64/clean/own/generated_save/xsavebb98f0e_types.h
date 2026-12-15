// xsavebb98f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsavebb98f0e {
#pragma pack(push, 1)
struct MpkgProvider;
struct MPKG;
struct Object_4;
struct Stream;
struct MemoryStream;
struct Object_7;
struct Object_8;
struct MpkgArchive;
struct Object_10;
struct Object_12;
struct MsarProvider;
struct Object_13;
struct StorageOperation;
struct Matrix4x4;
struct Object_16;
struct Object_17;
struct SizedStoragePool;
struct ArchiveTextWriter;
struct SaveStorage;
struct Object_21;

struct MpkgProvider {
    u8 unknown_0[0x14];
    Ref<MpkgArchive> mpkgArchive_14;
};
static_assert(sizeof(MpkgProvider) == 0x18);
struct MPKG {
    u8 unknown_0[0x4];
    String field_4;
    Ref<Object_8> field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(MPKG) == 0x34);
struct Object_4 {
    Ref<String> field_0;
};
static_assert(sizeof(Object_4) == 0x4);
struct Stream {
    u8 unknown_0[0x4];
    s32 actual;
};
static_assert(sizeof(Stream) == 0x8);
struct MemoryStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MemoryStream) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct MpkgArchive {
    u8 unknown_0[0x4];
    String field_4;
    Ref<Object_10> field_C;
    u8 unknown_10[0x18];
    s32 field_28;
};
static_assert(sizeof(MpkgArchive) == 0x2C);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<String> field_4;
    Ref<String> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct MsarProvider {
    s32 field_0;
    u8 unknown_4[0x4];
    u32 field_8;
    u8 unknown_C[0x8];
    Ref<Object_13> field_14;
    Object_12 field_18;
};
static_assert(sizeof(MsarProvider) == 0x28);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct StorageOperation {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StorageOperation) == 0x4);
struct Matrix4x4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Matrix4x4) == 0x40);
struct Object_16 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_16) == 0x40);
struct Object_17 {
    s32 field_0;
    Ref<char> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct ArchiveTextWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveTextWriter) == 0x4);
struct SaveStorage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SaveStorage) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
#pragma pack(pop)
}
