// xsave408200e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave408200e {
#pragma pack(push, 1)
struct ArchiveTextWriter;
struct SizedStoragePool;
struct PcStorage;
struct LegacySboString;
struct EnumNodePool;
struct Object_7;
struct Object_9;
struct Object_8;
struct ByteGrid;
struct Grid;
struct Object_12;
struct Vector3f;
struct Matrix;
struct EntityPose;
struct SaveStorage;

struct ArchiveTextWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveTextWriter) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct PcStorage {
    u8 unknown_0[0x534];
    s32 field_534;
};
static_assert(sizeof(PcStorage) == 0x538);
struct LegacySboString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LegacySboString) == 0x4);
struct EnumNodePool {
    u8 unknown_0[0x28];
    Ref<Object_7> field_28;
    u32 field_2C;
    u8 unknown_30[0x4];
    s32 field_34;
};
static_assert(sizeof(EnumNodePool) == 0x38);
struct Object_7 {
    Ref<Object_8> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    u32 field_0;
    u8 unknown_4[0x10];
    u32 field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct Object_8 {
    u8 unknown_0[0x10];
    Object_9 field_10;
    u8 unknown_28[0x558];
    u16 field_580;
    u8 unknown_582[0x2];
};
static_assert(sizeof(Object_8) == 0x584);
struct ByteGrid {
    Ref<u8> items_0[1];
};
static_assert(sizeof(ByteGrid) == 0x4);
struct Grid {
    s32 field_0;
};
static_assert(sizeof(Grid) == 0x4);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_12) == 0xC);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EntityPose {
    u8 unknown_0[0x3C];
    Ref<EntityPose> parent;
    u8 unknown_40[0x34];
    Matrix local;
    u8 unknown_78[0x50];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 unknown_D0[0x3C];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
};
static_assert(sizeof(EntityPose) == 0x114);
struct SaveStorage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SaveStorage) == 0x4);
#pragma pack(pop)
}
