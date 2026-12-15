// xeffects4ba870e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects4ba870e {
#pragma pack(push, 1)
struct Object_3;
struct Object_2;
struct SceneRecord;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Game;
struct LiveEffectReferences;
struct Object_10;
struct EffectHandleVector;
struct Object_12;
struct Object_13;
struct Object_15;
struct EffectManager;
struct ParticleRecordArray;
struct Object_17;
struct Object_19;
struct Object_18;
struct ParticleRecordContainer;
struct Object_21;
struct SceneProperty;
struct Object_23;
struct Object_24;
struct SceneDatabase;
struct SceneRenderer;

struct Object_3 {
    float field_0;
    u32 field_4;
    u8 unknown_8[0x20];
};
static_assert(sizeof(Object_3) == 0x28);
struct Object_2 {
    u8 unknown_0[0x1C];
    Object_3 items_1C[1];
};
static_assert(sizeof(Object_2) == 0x44);
struct SceneRecord {
    u8 unknown_0[0xC84];
    s32 field_C84;
    u8 items_C88[40];
};
static_assert(sizeof(SceneRecord) == 0xCB0);
struct Object_4 {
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
static_assert(sizeof(Object_4) == 0x40);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    float field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Game {
    u8 unknown_0[0x614];
    s32 gameMode;
    u8 unknown_618[0x4];
    u8 oneSlotAlways;
    u8 unknown_61D[0x19C7];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct LiveEffectReferences {
    Ref<Ref<Object_10>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(LiveEffectReferences) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct EffectHandleVector {
    Ref<Ref<Object_13>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(EffectHandleVector) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct EffectManager {
    s32 originalVtableIdentity00;
    Object_15 toDelete;
    s32 effects;
    s32 field_14;
    s32 field_18;
    s32 jobs;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(EffectManager) == 0x28);
struct ParticleRecordArray {
    Ref<Object_17> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ParticleRecordArray) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    Object_19 field_8;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_18) == 0x28);
struct ParticleRecordContainer {
    u32 table;
    ParticleRecordArray field_4;
};
static_assert(sizeof(ParticleRecordContainer) == 0x10);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct Object_23 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    s32 field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_23) == 0x28);
struct Object_24 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    float field_28;
};
static_assert(sizeof(Object_24) == 0x2C);
struct SceneDatabase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneDatabase) == 0x4);
struct SceneRenderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRenderer) == 0x4);
#pragma pack(pop)
}
