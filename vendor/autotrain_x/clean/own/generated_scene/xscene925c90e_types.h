// xscene925c90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene925c90e {
#pragma pack(push, 1)
struct ObserverEndpoint;
struct Object_2;
struct Object_3;
struct BSP;
struct Object_5;
struct Object_7;
struct SizedStoragePool;
struct HitRecord;
struct Object_9;
struct Entity;
struct SEntity;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct MissionEntity;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct DeferredEntityEventQueue;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_28;
struct Landscape;
struct CriticalSection;
struct EntityRegistry;
struct Object_31;
struct GameEntity;
struct Object_33;
struct Object_34;
struct EntityIdTable;

struct ObserverEndpoint {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(ObserverEndpoint) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct Object_5 {
    u8 unknown_0[0x3C];
    Ref<Object_7> field_3C;
};
static_assert(sizeof(Object_5) == 0x40);
struct Object_7 {
    u8 unknown_0[0x3C];
    Ref<Object_7> field_3C;
};
static_assert(sizeof(Object_7) == 0x40);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct HitRecord {
    Ref<Entity> unit;
    u8 unknown_4[0x50];
    float field_54;
    float field_58;
    float field_5C;
};
static_assert(sizeof(HitRecord) == 0x60);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    HitRecord field_8;
};
static_assert(sizeof(Object_9) == 0x68);
struct Entity {
    u8 unknown_0[0x5E];
    u8 isRemoved;
    u8 field_5F;
};
static_assert(sizeof(Entity) == 0x60);
struct SEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SEntity) == 0x4);
struct Object_13 {
    Ref<SEntity> sEntity_0;
    s32 field_4;
    Ref<Object_15> field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_15) == 0x1C);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_17>> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct MissionEntity {
    u8 unknown_0[0x44];
    Ref<MissionEntity> missionEntity_44;
    Ref<MissionEntity> missionEntity_48;
    u8 unknown_4C[0x13];
    u8 field_5F;
    u8 field_60;
    u8 unknown_61[0xF];
    Ref<MissionEntity> missionEntity_70;
};
static_assert(sizeof(MissionEntity) == 0x74);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_20) == 0x1C);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_22>> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct DeferredEntityEventQueue {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
};
static_assert(sizeof(DeferredEntityEventQueue) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_25) == 0x1C);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_28 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Landscape {
    u8 unknown_0[0x184];
    u8 field_184;
    u8 unknown_185[0x3];
    Object_28 field_188;
    u8 unknown_190[0x1C];
    s32 items_1AC[1];
    u8 unknown_1B0[0x28];
    s32 field_1D8;
    u8 field_1DC;
    u8 unknown_1DD[0x3];
    s32 field_1E0;
};
static_assert(sizeof(Landscape) == 0x1E4);
struct CriticalSection {
    s32 field_0;
};
static_assert(sizeof(CriticalSection) == 0x4);
struct EntityRegistry {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(EntityRegistry) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct GameEntity {
    u32 table;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u16 field_174;
    u8 unknown_176[0x2];
    s32 field_178;
    s32 field_17C;
    s32 field_180;
    u8 field_184;
    u8 unknown_185[0x27];
    s32 field_1AC;
    s32 field_1B0;
    s32 field_1B4;
    s32 field_1B8;
    s32 field_1BC;
    s32 field_1C0;
    s32 field_1C4;
    s32 field_1C8;
    s32 field_1CC;
    float field_1D0;
    u8 field_1D4;
    u8 unknown_1D5[0x3];
};
static_assert(sizeof(GameEntity) == 0x1D8);
struct Object_33 {
    u8 unknown_0[0x4];
    Ref<Object_34> field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_34) == 0x1C);
struct EntityIdTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityIdTable) == 0x4);
#pragma pack(pop)
}
