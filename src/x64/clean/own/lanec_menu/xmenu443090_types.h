// xmenu443090_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu443090 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_4;
struct Object_5;
struct Squadron;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Entity;
struct Circle2D;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct SubmarineUnit;
struct Object_17;
struct GameSettings;
struct Object_19;
struct Object_20;
struct Bad_alloc_std;
struct Object_22;
struct Object_23;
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
struct Object_36;
struct PooledStringList;
struct WeaponKind;
struct ReferenceSlot;
struct Object_41;
struct RendererTexturePointerArray;
struct Object_43;
struct ScenePropertyBag;
struct Object_45;
struct SceneUnit;
struct Object_47;
struct Object_48;
struct Object_49;
struct LuaStateOwner;
struct Object_50;
struct ObserverMember;
struct Observer;
struct DeviceClass;
struct LuaObject;
struct DeviceClassRegistry;
struct Object_56;
struct SizedStoragePool;
struct BSP;
struct VehicleClass;
struct WarningManager;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    Ref<Object_7> field_0;
    Ref<Object_8> field_4;
    Ref<Object_6> field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_5 {
    Ref<Object_9> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Squadron {
    u8 unknown_0[0x3CC];
    s32 planes;
    u8 items_3D0[8];
    Object_4 field_3D8;
};
static_assert(sizeof(Squadron) == 0x3EC);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Circle2D {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Circle2D) == 0x4);
struct Object_12 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct SubmarineUnit {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x6A];
    u8 field_C8;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0x434];
    Ref<GameSettings> gameSettings_538;
    u8 unknown_53C[0xCC8];
    float field_1204;
    u8 unknown_1208[0x74];
    float field_127C;
    u8 field_1280;
    u8 field_1281;
    u8 unknown_1282[0x2];
    float field_1284;
};
static_assert(sizeof(SubmarineUnit) == 0x1288);
struct Object_17 {
    u8 unknown_0[0x4AC];
    float field_4AC;
    float field_4B0;
    u8 unknown_4B4[0x4];
    float field_4B8;
    float field_4BC;
    float field_4C0;
};
static_assert(sizeof(Object_17) == 0x4C4);
struct GameSettings {
    u8 unknown_0[0x838];
    float field_838;
    float field_83C;
};
static_assert(sizeof(GameSettings) == 0x840);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_23> field_0;
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<Object_24> field_0;
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    Ref<Object_24> field_0;
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    Ref<Object_27> field_0;
    Ref<Object_27> field_4;
    Ref<Object_27> field_8;
    s32 field_C;
    u8 unknown_10[0x5];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_27) == 0x18);
struct Object_28 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct Object_29 {
    u8 unknown_0[0x10];
    Ref<Object_30> field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    u8 unknown_24[0x8];
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(Object_29) == 0x34);
struct Object_30 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 field_14;
    u8 unknown_15[0x7];
    u32 field_1C;
    u8 unknown_20[0x14];
    s32 field_34;
    u8 unknown_38[0x4];
    s32 field_3C;
};
static_assert(sizeof(Object_30) == 0x40);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_31) == 0x10);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct PooledStringList {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(PooledStringList) == 0x8);
struct WeaponKind {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponKind) == 0x4);
struct ReferenceSlot {
    Ref<Object_41> field_0;
};
static_assert(sizeof(ReferenceSlot) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct RendererTexturePointerArray {
    Ref<Object_43> field_0;
    s32 field_4;
};
static_assert(sizeof(RendererTexturePointerArray) == 0x8);
struct Object_43 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_45 {
    u8 unknown_0[0xC];
    Ref<VehicleClass> vehicleClass_C;
};
static_assert(sizeof(Object_45) == 0x10);
struct SceneUnit {
    u8 unknown_0[0x154];
    String field_154;
};
static_assert(sizeof(SceneUnit) == 0x15C);
struct Object_47 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_47) == 0x4);
struct Object_48 {
    u8 unknown_0[0x4];
    Ref<Object_49> field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct Object_49 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_49) == 0x14);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_50 {
    u8 unknown_0[0x19CC];
    s32 field_19CC;
    u8 unknown_19D0[0x3C];
    LuaStateOwner field_1A0C;
};
static_assert(sizeof(Object_50) == 0x1A10);
struct ObserverMember {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObserverMember) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct DeviceClass {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(DeviceClass) == 0x8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct DeviceClassRegistry {
    Ref<BSP> bsp_0[2];
};
static_assert(sizeof(DeviceClassRegistry) == 0x8);
struct Object_56 {
    u8 unknown_0[0x4];
    DeviceClassRegistry field_4;
};
static_assert(sizeof(Object_56) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x3];
    s32 field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(SizedStoragePool) == 0x8);
struct BSP {
    u8 unknown_0[0x1];
    u8 items_1[7];
    u8 unknown_8[0x64];
    Ref<DeviceClass> deviceClass_6C;
};
static_assert(sizeof(BSP) == 0x70);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
