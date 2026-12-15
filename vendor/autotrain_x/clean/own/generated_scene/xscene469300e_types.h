// xscene469300e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene469300e {
#pragma pack(push, 1)
struct Matrix;
struct SceneHiddenEntityRecord;
struct Object_4;
struct SceneNameHash;
struct Object_7;
struct Object_8;
struct SceneDatabase;
struct Object_9;
struct Object_10;
struct SizedStoragePool;
struct SceneTokenizer;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct CString;
struct SceneRecord;
struct Object_19;
struct Object_20;
struct Object_21;
struct EntityPose;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_28;
struct SceneClassMap;
struct Object_29;
struct Object_30;
struct Object_31;
struct EntityRegistry;

struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct SceneHiddenEntityRecord {
    s32 properties;
    Ref<Object_4> myhead;
    s32 name;
    s32 className;
    s32 party;
    Matrix frame;
    u8 unknown_18[0x3C];
    String parentName;
};
static_assert(sizeof(SceneHiddenEntityRecord) == 0x5C);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct SceneNameHash {
    Ref<Object_8> next0c;
    Ref<Object_13> field_4;
};
static_assert(sizeof(SceneNameHash) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    Ref<Object_13> field_0;
    Ref<Object_8> field_4;
    Ref<SceneRecord> sceneRecord_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct SceneDatabase {
    s32 field_0;
    SceneNameHash field_4;
    u8 unknown_C[0xC];
    Object_7 field_18;
    u8 unknown_24[0x4];
    Ref<Object_14> field_28;
    Ref<Object_14> field_2C;
    u8 unknown_30[0x4];
    Object_8 field_34;
    u8 unknown_40[0x110];
    Ref<Object_20> field_150;
};
static_assert(sizeof(SceneDatabase) == 0x154);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    Ref<Object_9> field_8;
    u8 unknown_C[0x8];
    Ref<Object_31> field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct SizedStoragePool {
    s32 config;
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct SceneTokenizer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneTokenizer) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    Ref<SizedStoragePool> sizedStoragePool_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    Ref<Object_15> items_0[1];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct SceneRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRecord) == 0x4);
struct Object_19 {
    u16 field_0;
    u16 field_2;
    Ref<Object_25> field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    Ref<Object_21> field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    Ref<EntityPose> entityPose_0;
    u8 unknown_4[0x4];
    Ref<CString> cString_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_21) == 0x14);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    Ref<Object_24> field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_25) == 0x178);
struct Object_26 {
    u8 unknown_0[0x19CC];
    Ref<EntityRegistry> entityRegistry_19CC;
};
static_assert(sizeof(Object_26) == 0x19D0);
struct Object_28 {
    Ref<String> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct SceneClassMap {
    u8 unknown_0[0x4];
    s32 field_4;
    Object_28 value;
};
static_assert(sizeof(SceneClassMap) == 0x10);
struct Object_29 {
    u8 unknown_0[0x500];
    u16 items_500[1];
    u8 unknown_502[0x7E];
    u16 field_580;
    u8 unknown_582[0x2];
};
static_assert(sizeof(Object_29) == 0x584);
struct Object_30 {
    Ref<Object_7> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct EntityRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityRegistry) == 0x4);
#pragma pack(pop)
}
