#pragma once
#include "../auto/auto_support.h"

namespace game::h46b730 {
#pragma pack(push, 1)
struct Object_2;
struct SceneClassMap;
struct Object_4;
struct SceneDatabase;
struct Object_5;
struct Object_7;
struct PointerVector;
struct Game;
struct EntityWorld;
struct SizedStoragePool;
struct MissionEntity;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Manager21D0;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<char> field_4;
    Ref<char> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct SceneClassMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneClassMap) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<char> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct SceneDatabase {
    u8 unknown_0[0x24];
    Object_2 field_24;
    u8 unknown_30[0x4];
    SceneClassMap field_34;
    u8 unknown_38[0x120];
    Object_4 field_158;
};
static_assert(sizeof(SceneDatabase) == 0x160);
struct Object_5 {
    Ref<SizedStoragePool> sizedStoragePool_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<char> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct PointerVector {
    u8 unknown_0[0x4];
    Ref<Ref<MissionEntity>> field_4;
    Ref<Object_13> field_8;
    s32 field_C;
};
static_assert(sizeof(PointerVector) == 0x10);
struct Game {
    u8 unknown_0[0x19CC];
    Ref<EntityWorld> world;
    u8 unknown_19D0[0x800];
    Ref<Manager21D0> sounds;
};
static_assert(sizeof(Game) == 0x21D4);
struct EntityWorld {
    u8 unknown_0[0x8];
    Ref<Ref<SizedStoragePool>> field_8;
};
static_assert(sizeof(EntityWorld) == 0xC);
struct SizedStoragePool {
    s32 config;
    s32 field_4;
    u8 unknown_8[0x3C];
    Ref<SizedStoragePool> sizedStoragePool_44;
    Ref<SizedStoragePool> sizedStoragePool_48;
    u8 unknown_4C[0x4];
    s32 field_50;
    u8 unknown_54[0x70];
    Ref<SizedStoragePool> sizedStoragePool_C4;
};
static_assert(sizeof(SizedStoragePool) == 0xC8);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
struct Object_13 {
    Ref<SizedStoragePool> sizedStoragePool_0;
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    u32 field_14;
    u8 unknown_18[0x3C];
    s32 field_54;
    s32 field_58;
};
static_assert(sizeof(Object_14) == 0x5C);
struct Object_15 {
    u8 unknown_0[0x8];
    Ref<SizedStoragePool> sizedStoragePool_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<char> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0xC0];
    s32 field_C0;
};
static_assert(sizeof(Object_17) == 0xC4);
struct Manager21D0 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Manager21D0) == 0x4);
#pragma pack(pop)
}
