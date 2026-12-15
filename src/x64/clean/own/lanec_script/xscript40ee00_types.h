// xscript40ee00_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript40ee00 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_7;
struct Object_6;
struct Object_8;
struct SizedStoragePool;
struct RenderBatch;
struct RenderDiagnostics;
struct Object_13;
struct Vector3f;
struct Matrix;
struct GunneryTargetRecord;
struct Vector3;
struct Object_18;
struct Matrix4f;
struct EntityPose;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct FileStore;
struct Object_27;
struct Object_28;
struct WeaponController;
struct Object_30;
struct Object_31;
struct MCatapult;
struct Object_33;
struct Node;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;

struct Object_1 {
    double field_0;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_1) == 0x1C);
struct Object_2 {
    u8 unknown_0[0x7];
    u8 field_7;
    u8 unknown_8[0x4];
    s32 field_C;
    Ref<Object_6> field_10;
    u8 unknown_14[0x8];
    s32 field_1C;
};
static_assert(sizeof(Object_2) == 0x20);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
    Ref<Object_3> field_1C;
};
static_assert(sizeof(Object_3) == 0x20);
struct Object_4 {
    s32 field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_6 {
    u8 items_0[1];
};
static_assert(sizeof(Object_6) == 0x1);
struct Object_8 {
    s32 field_0;
    u8 unknown_4[0x1C];
    u32 field_20;
};
static_assert(sizeof(Object_8) == 0x24);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct RenderBatch {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(RenderBatch) == 0x14);
struct RenderDiagnostics {
    u8 unknown_0[0x684];
    String field_684;
};
static_assert(sizeof(RenderDiagnostics) == 0x68C);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    Vector3f up;
    float w1;
    Vector3f forward;
};
static_assert(sizeof(Matrix) == 0x2C);
struct GunneryTargetRecord {
    u8 unknown_0[0x14];
    Ref<Object_21> field_14;
    Ref<EntityPose> entityPose_18;
    Ref<EntityPose> entityPose_1C;
    Matrix field_20;
    u8 unknown_4C[0x4];
    float field_50;
    u8 unknown_54[0x4];
    float field_58;
    u8 unknown_5C[0x4];
    float field_60;
    float field_64;
    float field_68;
    s32 field_6C;
    float field_70;
    Vector3f field_74;
    float field_80;
    float field_84;
    u8 field_88;
    u8 unknown_89[0x3];
};
static_assert(sizeof(GunneryTargetRecord) == 0x8C);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector3) == 0x10);
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Matrix4f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix4f) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 unknown_F8[0x4];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x288];
    Ref<Object_21> field_390;
    u8 unknown_394[0xFC];
    float field_490;
};
static_assert(sizeof(EntityPose) == 0x494);
struct Object_21 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x10];
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_21) == 0x24);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0xC];
    float field_C;
    u8 unknown_10[0x18];
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_23) == 0x30);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<s32> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct FileStore {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(FileStore) == 0x8);
struct Object_27 {
    Ref<FileStore> fileStore_0;
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    Ref<FileStore> fileStore_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct WeaponController {
    u8 unknown_0[0x974];
    Ref<Object_30> field_974;
    u8 unknown_978[0x1C];
    s32 field_994;
};
static_assert(sizeof(WeaponController) == 0x998);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct MCatapult {
    u8 unknown_0[0xA4];
    float field_A4;
    float field_A8;
    float field_AC;
    u8 unknown_B0[0x30C];
    Ref<Node> node_3BC;
    u8 unknown_3C0[0x8];
    Ref<Node> node_3C8;
    u8 unknown_3CC[0x28];
    Ref<Object_38> field_3F4;
    u8 unknown_3F8[0xB0];
    Ref<Object_36> field_4A8;
    u8 unknown_4AC[0x8];
    float field_4B4;
    float field_4B8;
    u8 unknown_4BC[0x10];
    float field_4CC;
};
static_assert(sizeof(MCatapult) == 0x4D0);
struct Object_33 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    Matrix field_1C;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    Matrix field_5C;
    u8 unknown_88[0x4];
    float field_8C;
    float field_90;
    float field_94;
    u8 unknown_98[0x4];
    Matrix field_9C;
    u8 unknown_C8[0x14];
    Matrix field_DC;
    u8 unknown_108[0x14];
    Matrix field_11C;
    u8 unknown_148[0x14];
    Matrix field_15C;
    u8 unknown_188[0x14];
    Matrix field_19C;
};
static_assert(sizeof(Object_33) == 0x1C8);
struct Node {
    u32 table;
};
static_assert(sizeof(Node) == 0x4);
struct Object_35 {
    u8 unknown_0[0x30];
    Vec3 field_30;
};
static_assert(sizeof(Object_35) == 0x3C);
struct Object_36 {
    u8 unknown_0[0x3D0];
    Ref<Object_37> field_3D0;
};
static_assert(sizeof(Object_36) == 0x3D4);
struct Object_37 {
    u8 unknown_0[0x900];
    s32 field_900;
};
static_assert(sizeof(Object_37) == 0x904);
struct Object_38 {
    u8 unknown_0[0xE8];
    float field_E8;
};
static_assert(sizeof(Object_38) == 0xEC);
#pragma pack(pop)
}
