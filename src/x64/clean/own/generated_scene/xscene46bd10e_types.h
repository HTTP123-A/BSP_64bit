// xscene46bd10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene46bd10e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct SceneClassMap;
struct Object_5;
struct Object_6;
struct SceneDatabase;
struct Object_7;
struct Matrix;
struct Object_8;
struct Object_10;
struct Object_11;
struct Object_13;
struct SceneEntity;
struct ScenePropertyBag;
struct EntityPose;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Game;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct HitRecord;
struct Object_37;
struct EntityRegistry;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<char> sizedStoragePool_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct SceneClassMap {
    s32 key;
};
static_assert(sizeof(SceneClassMap) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_34> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_35> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct SceneDatabase {
    u32 table;
    u8 field_4;
    u8 unknown_5[0x7];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    Object_2 field_18;
    Object_3 field_24;
    s32 field_30;
    SceneClassMap field_34;
    s32 field_38;
    u32 field_3C;
    u8 unknown_40[0xFC];
    s32 field_13C;
    s32 field_140;
    s32 field_144;
    s32 field_148;
    s32 field_14C;
    s32 field_150;
    s32 field_154;
    Object_5 field_158;
    Object_6 field_164;
};
static_assert(sizeof(SceneDatabase) == 0x170);
struct Object_7 {
    Ref<Object_2> field_0;
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Matrix {
    u8 unknown_0[0x30];
    float place;
    float field_34;
    float field_38;
};
static_assert(sizeof(Matrix) == 0x3C);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_4;
    u8 unknown_8[0x4];
    Ref<EntityPose> entityPose_C;
    u8 unknown_10[0x4];
    Matrix field_14;
    u8 unknown_50[0x4];
    s32 field_54;
    s32 field_58;
};
static_assert(sizeof(Object_8) == 0x5C);
struct Object_10 {
    Ref<Object_11> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct SceneEntity {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x18];
    u32 field_24;
    u8 unknown_28[0x13C];
    Object_13 field_164;
};
static_assert(sizeof(SceneEntity) == 0x16C);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x8];
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_19 {
    Ref<EntityPose> entityPose_0;
    Ref<Matrix> matrix_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
    s32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    u8 field_0;
};
static_assert(sizeof(Object_20) == 0x1);
struct Object_21 {
    u8 unknown_0[0x30];
    float field_30;
    u8 unknown_34[0x4];
    float field_38;
};
static_assert(sizeof(Object_21) == 0x3C);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Game {
    u8 unknown_0[0x19CC];
    Ref<EntityRegistry> world;
    u8 unknown_19D0[0x568C];
    float field_705C;
    u8 unknown_7060[0x4];
    float field_7064;
    float field_7068;
    u8 unknown_706C[0x4];
    float field_7070;
    float field_7074;
    u8 unknown_7078[0x4];
    float field_707C;
    float field_7080;
    u8 unknown_7084[0x4];
    float field_7088;
    float field_708C;
    u8 unknown_7090[0x4];
    float field_7094;
    float field_7098;
    u8 unknown_709C[0x4];
    float field_70A0;
    float field_70A4;
    u8 unknown_70A8[0x4];
    float field_70AC;
    float field_70B0;
    u8 unknown_70B4[0x4];
    float field_70B8;
    float field_70BC;
    u8 unknown_70C0[0x4];
    float field_70C4;
    float field_70C8;
    u8 unknown_70CC[0x4];
    float field_70D0;
    float field_70D4;
    u8 unknown_70D8[0x4];
    float field_70DC;
    float field_70E0;
    u8 unknown_70E4[0x4];
    float field_70E8;
    float field_70EC;
    u8 unknown_70F0[0x4];
    float field_70F4;
    float field_70F8;
    u8 unknown_70FC[0x4];
    float field_7100;
    float field_7104;
    u8 unknown_7108[0x4];
    float field_710C;
    float field_7110;
    u8 unknown_7114[0x4];
    float field_7118;
};
static_assert(sizeof(Game) == 0x711C);
struct Object_24 {
    Ref<EntityPose> entityPose_0;
    Ref<char> sizedStoragePool_4;
    Ref<SceneDatabase> sceneDatabase_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(Object_24) == 0x40);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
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
static_assert(sizeof(Object_26) == 0x40);
struct Object_27 {
    u8 unknown_0[0x8];
    Ref<Object_28> field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct Object_28 {
    Ref<ScenePropertyBag> scenePropertyBag_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0xC0];
    s32 field_C0;
};
static_assert(sizeof(Object_29) == 0xC4);
struct Object_30 {
    Ref<EntityPose> entityPose_0;
    Ref<char> sizedStoragePool_4;
    Ref<SceneDatabase> sceneDatabase_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
};
static_assert(sizeof(Object_30) == 0x44);
struct Object_31 {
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
static_assert(sizeof(Object_31) == 0x40);
struct Object_32 {
    u8 unknown_0[0xC0];
    s32 field_C0;
};
static_assert(sizeof(Object_32) == 0xC4);
struct Object_33 {
    s32 field_0;
    Ref<SceneDatabase> sceneDatabase_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    Ref<Object_34> field_0;
    Ref<Object_34> field_4;
    Ref<Object_34> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_34) == 0x14);
struct Object_35 {
    Ref<Object_35> field_0;
    Ref<Object_35> field_4;
    Ref<Object_35> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_35) == 0x14);
struct HitRecord {
    s32 unit;
};
static_assert(sizeof(HitRecord) == 0x4);
struct Object_37 {
    u8 unknown_0[0x178];
    s32 field_178;
};
static_assert(sizeof(Object_37) == 0x17C);
struct EntityRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityRegistry) == 0x4);
#pragma pack(pop)
}
