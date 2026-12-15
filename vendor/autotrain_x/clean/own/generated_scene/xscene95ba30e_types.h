// xscene95ba30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene95ba30e {
#pragma pack(push, 1)
struct VehicleClassRegistry;
struct Object_2;
struct Object_3;
struct Object_4;
struct VehicleClassStockQueue;
struct VehicleClass;
struct Object_7;
struct Object_8;
struct VehicleClassCensus;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_14;
struct VehicleClassModelData;
struct RefCountedPointerArray;
struct VehicleClassCFF790;
struct CharacterString;
struct Vector3f;
struct Matrix;
struct GameResource;
struct Object_21;
struct Object_23;
struct Object_22;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Entity;
struct Object_30;
struct Recon;
struct CallbackOwner;
struct EntityWarning;
struct Object_34;

struct VehicleClassRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClassRegistry) == 0x4);
struct Object_2 {
    u8 unknown_0[0x10];
    Ref<VehicleClass> vehicleClass_10[1];
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct VehicleClassStockQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClassStockQueue) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_8> field_4;
    Ref<VehicleClass> vehicleClass_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_8>> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct VehicleClassCensus {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClassCensus) == 0x4);
struct Object_10 {
    Ref<VehicleClassCensus> vehicleClassCensus_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    Ref<VehicleClassCensus> vehicleClassCensus_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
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
static_assert(sizeof(Object_12) == 0x44);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct VehicleClassModelData {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    Object_14 field_C;
};
static_assert(sizeof(VehicleClassModelData) == 0x18);
struct RefCountedPointerArray {
    Ref<Object_25> field_0;
    s32 field_4;
};
static_assert(sizeof(RefCountedPointerArray) == 0x8);
struct VehicleClassCFF790 {
    u8 unknown_0[0x50];
    Ref<GameResource> gameResource_50;
    u8 unknown_54[0x40];
    RefCountedPointerArray field_94;
    u8 unknown_9C[0x20];
    Ref<VehicleClassModelData> vehicleClassModelData_BC;
};
static_assert(sizeof(VehicleClassCFF790) == 0xC0);
struct CharacterString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CharacterString) == 0x4);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    CharacterString field_A4;
    u8 field_A8;
    u8 unknown_A9[0xF];
    s32 field_B8;
    u32 field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
    float field_CC;
    float field_D0;
    float field_D4;
    Vector3f field_D8;
};
static_assert(sizeof(Matrix) == 0xDC);
struct GameResource {
    u8 unknown_0[0x68];
    Ref<Object_21> field_68;
    Ref<Object_21> field_6C;
};
static_assert(sizeof(GameResource) == 0x70);
struct Object_21 {
    Ref<Object_22> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_23 {
    Ref<Object_23> field_0;
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_22 {
    u8 unknown_0[0xC];
    Object_23 field_C;
    u8 unknown_10[0xC];
    u32 field_1C;
    u32 field_20;
    s32 field_24;
    u8 unknown_28[0x20];
    Ref<Object_24> field_48;
    s32 field_4C;
};
static_assert(sizeof(Object_22) == 0x50);
struct Object_24 {
    float field_0;
    float field_4;
    float field_8;
    Vec3 field_C;
    Vec3 field_18;
};
static_assert(sizeof(Object_24) == 0x24);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x48];
    Ref<Object_27> field_48;
    s32 field_4C;
};
static_assert(sizeof(Object_26) == 0x50);
struct Object_27 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Vec3 field_18;
};
static_assert(sizeof(Object_27) == 0x24);
struct Object_28 {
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
static_assert(sizeof(Object_28) == 0x40);
struct Entity {
    u8 unknown_0[0x54];
    Ref<Recon> side;
};
static_assert(sizeof(Entity) == 0x58);
struct Object_30 {
    u8 unknown_0[0x18CC];
    Ref<Object_34> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_30) == 0x18F0);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct EntityWarning {
    u8 unknown_0[0x6C];
    CallbackOwner field_6C;
};
static_assert(sizeof(EntityWarning) == 0x70);
struct Object_34 {
    u8 unknown_0[0x28];
    Ref<Recon> recon_28;
};
static_assert(sizeof(Object_34) == 0x2C);
#pragma pack(pop)
}
