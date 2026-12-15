// xsceneaedc80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneaedc80e {
#pragma pack(push, 1)
struct TerrainBlock;
struct ParticleManagerPointers;
struct FoliageGroupManager;
struct Object_4;
struct SmartAreaEmissionDefinition;
struct Object_6;
struct Matrix;
struct Object_8;
struct Node;
struct Object_10;
struct StringAliasRecord;
struct ResourceRegistry;
struct SizedStoragePool;
struct ParticleClock;
struct LuaStateOwner;
struct WorldParameterTable;
struct LuaObject;

struct TerrainBlock {
    s32 field_0;
    u8 unknown_4[0x1C];
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(TerrainBlock) == 0x2C);
struct ParticleManagerPointers {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(ParticleManagerPointers) == 0x8);
struct FoliageGroupManager {
    s32 frameCounter;
    ParticleManagerPointers currentCamera;
    s32 lockedBuffer;
    ParticleManagerPointers shaderTime;
    s32 field_18;
    u8 unknown_1C[0x8];
    s32 field_24;
    s32 field_28;
    float field_2C;
    Ref<Object_4> field_30;
};
static_assert(sizeof(FoliageGroupManager) == 0x34);
struct Object_4 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct SmartAreaEmissionDefinition {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SmartAreaEmissionDefinition) == 0x4);
struct Object_6 {
    u8 unknown_0[0x60];
    u32 field_60;
    u8 unknown_64[0x3C];
    Ref<Object_8> field_A0;
    Ref<Node> node_A4;
};
static_assert(sizeof(Object_6) == 0xA8);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_8 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_8) == 0x74);
struct Node {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
    u8 unknown_F4[0xBC];
    u8 field_1B0;
    u8 unknown_1B1[0x3];
};
static_assert(sizeof(Node) == 0x1B4);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct StringAliasRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringAliasRecord) == 0x4);
struct ResourceRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ResourceRegistry) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct ParticleClock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ParticleClock) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct WorldParameterTable {
    u8 unknown_0[0x4];
    LuaStateOwner field_4;
};
static_assert(sizeof(WorldParameterTable) == 0x8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
#pragma pack(pop)
}
