// xeffectsb18900e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsb18900e {
#pragma pack(push, 1)
struct LightingRecord;
struct Material;
struct Object_3;
struct MaterialEffect;
struct Object_7;
struct Object_8;
struct MaterialEffectBase;
struct Object_9;
struct Object_10;
struct ParticleRecordContainer;
struct ParticleClock;
struct SizedStoragePool;
struct PooledStringList;
struct MaterialEffectCacheEntry;
struct Object_16;
struct RendererLua;
struct VFS;

struct LightingRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LightingRecord) == 0x4);
struct Material {
    s32 vtable;
    s32 references;
    s32 field_8;
    s32 actualPhysicalTypeIds0109dc30;
    s32 firstTexture;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u16 textureCount;
    u8 unknown_36[0x2];
    LightingRecord colour;
    u8 unknown_3C[0x40];
    Ref<Object_3> shader;
    u8 unknown_80[0x80];
    s32 parameterCount;
    s32 field_104;
    s32 field_108;
    u8 field_10C;
    u8 field_10D;
    u8 unknown_10E[0x2];
};
static_assert(sizeof(Material) == 0x110);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xAC];
    u8 field_B4;
    u8 unknown_B5[0x3];
};
static_assert(sizeof(Object_3) == 0xB8);
struct MaterialEffect {
    u8 unknown_0[0xB8];
    String field_B8;
};
static_assert(sizeof(MaterialEffect) == 0xC0);
struct Object_7 {
    u8 unknown_0[0x2C];
    u16 field_2C;
    u8 unknown_2E[0x2];
};
static_assert(sizeof(Object_7) == 0x30);
struct Object_8 {
    u8 unknown_0[0x58];
    u16 field_58;
    u8 unknown_5A[0x2];
};
static_assert(sizeof(Object_8) == 0x5C);
struct MaterialEffectBase {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x3];
    u8 items_C[46];
    u8 unknown_3A[0x2];
    u8 items_3C[90];
    u8 unknown_96[0x2];
    Ref<Object_9> field_98;
    u8 unknown_9C[0xC];
    s32 field_A8;
    u8 unknown_AC[0x8];
    u8 field_B4;
    u8 unknown_B5[0x3];
    String field_B8;
    s32 field_C0;
};
static_assert(sizeof(MaterialEffectBase) == 0xC4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct ParticleRecordContainer {
    s32 field_0;
};
static_assert(sizeof(ParticleRecordContainer) == 0x4);
struct ParticleClock {
    s32 vtable;
    ParticleRecordContainer lifetimeVtable;
};
static_assert(sizeof(ParticleClock) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct PooledStringList {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(PooledStringList) == 0x8);
struct MaterialEffectCacheEntry {
    s32 field_0;
    s32 field_4;
    PooledStringList field_8;
    u8 unknown_10[0x4];
    Ref<char> field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(MaterialEffectCacheEntry) == 0x2C);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct RendererLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RendererLua) == 0x4);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
