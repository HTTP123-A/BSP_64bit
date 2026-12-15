// xscene696340e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene696340e {
#pragma pack(push, 1)
struct ObserverEndpoint;
struct Entity;
struct EntityPose;
struct Vector3f;
struct Object_6;
struct BuildingPad;
struct Observer;
struct Object_9;
struct EntryList;
struct Object_10;
struct Object_11;
struct Object_12;
struct SizedStoragePool;
struct Object_14;
struct LuaObject;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_21;
struct MissionEntityNameMap;
struct Object_22;
struct Object_23;
struct ScenePosition;
struct ScenePropertyBag;
struct SceneProperty;
struct EntityRegistry;
struct LandingTroopManager;

struct ObserverEndpoint {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverEndpoint) == 0x4);
struct Entity {
    u8 unknown_0[0xC8];
    u8 worldIsFresh;
    u8 unknown_C9[0x23];
    float field_EC;
    u8 unknown_F0[0x4];
    float field_F4;
    u8 unknown_F8[0x250];
    Ref<Ref<Object_23>> field_348;
    s32 field_34C;
};
static_assert(sizeof(Entity) == 0x350);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_6 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct BuildingPad {
    u8 unknown_0[0x1E4];
    Object_6 field_1E4;
};
static_assert(sizeof(BuildingPad) == 0x1FC);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct EntryList {
    u8 unknown_0[0x1FC];
    Object_9 field_1FC;
};
static_assert(sizeof(EntryList) == 0x204);
struct Object_10 {
    u8 unknown_0[0x19CC];
    Ref<EntityRegistry> entityRegistry_19CC;
    u8 unknown_19D0[0x800];
    Ref<LandingTroopManager> landingTroopManager_21D0;
};
static_assert(sizeof(Object_10) == 0x21D4);
struct Object_11 {
    Ref<Object_11> field_0;
    u8 unknown_4[0x4];
    Ref<Object_12> field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_14 {
    s32 field_0;
    Ref<SizedStoragePool> sizedStoragePool_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    float owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct Object_17 {
    s32 field_0;
    Ref<SizedStoragePool> sizedStoragePool_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct MissionEntityNameMap {
    s32 field_0;
    Object_21 field_4;
};
static_assert(sizeof(MissionEntityNameMap) == 0x10);
struct Object_22 {
    Ref<Object_22> field_0;
    Ref<Object_22> field_4;
    Ref<Object_22> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_22) == 0x1C);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct ScenePosition {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(ScenePosition) == 0xC);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct SceneProperty {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneProperty) == 0x4);
struct EntityRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityRegistry) == 0x4);
struct LandingTroopManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandingTroopManager) == 0x4);
#pragma pack(pop)
}
