// xscript470820e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript470820e {
#pragma pack(push, 1)
struct AnimClass;
struct Object_2;
struct Object_3;
struct Object_4;
struct CloudClass;
struct GameResource;
struct SizedStoragePool;
struct CloudManager;
struct SoldierFakeEffect;
struct EffectHandle;
struct Object_12;
struct PodPointerArray;
struct SoldierType;
struct NamedClassBase;
struct TrafficRecord;
struct LuaTable;
struct ScenePropertyBag;
struct PlanePartClass;
struct ShipPartClass;
struct Atmosphere;
struct LuaMachine;

struct AnimClass {
    u8 unknown_0[0x28];
    float radius;
};
static_assert(sizeof(AnimClass) == 0x2C);
struct Object_2 {
    u8 unknown_0[0x19E8];
    Ref<Atmosphere> atmosphere_19E8;
    u8 unknown_19EC[0x1C];
    Ref<Object_3> field_1A08;
};
static_assert(sizeof(Object_2) == 0x1A0C);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x1A4];
    s32 field_1A4;
};
static_assert(sizeof(Object_4) == 0x1A8);
struct CloudClass {
    u8 unknown_0[0x10];
    Ref<GameResource> meshResource;
    u8 unknown_14[0x14];
    s32 particleSystem;
    String texture;
    Ref<char> cloudType;
};
static_assert(sizeof(CloudClass) == 0x38);
struct GameResource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameResource) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct CloudManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudManager) == 0x4);
struct SoldierFakeEffect {
    Ref<Object_12> field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(SoldierFakeEffect) == 0x14);
struct EffectHandle {
    Ref<char> luaObject_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct PodPointerArray {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(PodPointerArray) == 0xC);
struct SoldierType {
    s32 fireChance;
    s32 outingDelay;
    PodPointerArray isSoldier;
    float animRunCount;
    float animFireCount;
    float animDieCount;
    float animIdleCount;
    float field_24;
    float field_28;
    Ref<char> luaObject_2C;
    Ref<char> luaObject_30;
    Ref<char> luaObject_34;
    u8 unknown_38[0x1];
    u8 field_39;
    u8 unknown_3A[0x2];
};
static_assert(sizeof(SoldierType) == 0x3C);
struct NamedClassBase {
    u8 unknown_0[0x10];
    Ref<GameResource> gameResource_10;
    Ref<Object_12> field_14;
    float field_18;
    float field_1C;
    float field_20;
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(NamedClassBase) == 0x28);
struct TrafficRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrafficRecord) == 0x4);
struct LuaTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaTable) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct PlanePartClass {
    u8 unknown_0[0x28];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    Ref<Object_12> field_5C;
    Ref<Object_12> field_60;
};
static_assert(sizeof(PlanePartClass) == 0x64);
struct ShipPartClass {
    u8 unknown_0[0x28];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    Ref<Object_12> field_54;
    Ref<Object_12> field_58;
};
static_assert(sizeof(ShipPartClass) == 0x5C);
struct Atmosphere {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Atmosphere) == 0x4);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
#pragma pack(pop)
}
