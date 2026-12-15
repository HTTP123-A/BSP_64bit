#pragma once
#include "../auto/auto_support.h"

namespace game::h960230 {
#pragma pack(push, 1)
struct RefCountedPointerArray;
struct Object_3;
struct Object_5;
struct Length_error_std;
struct Object_7;
struct GunPlatform;
struct VehicleClass;
struct LuaObject;
struct PointerArray;
struct AuthoredArc;
struct CameraPosition;
struct EffectHandle;
struct Object_11;
struct DeviceClass;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_23;
struct Object_22;
struct Object_24;
struct Object_26;
struct Object_25;
struct Object_27;
struct PodPointerArray;
struct Object_29;
struct SizedStoragePool;
struct SoundSampleCache;
struct Object_32;

struct AuthoredArc {
    u8 flags;
    u8 unknown_1[0x3];
    float minHorizontal;
    float maxHorizontal;
    float minVertical;
    float maxVertical;
};
static_assert(sizeof(AuthoredArc) == 0x14);
struct CameraPosition {
    String name;
    float values[16];
    float limits[4];
    u8 pureCut;
    u8 unknown_59[0x3];
};
static_assert(sizeof(CameraPosition) == 0x5C);
struct RefCountedPointerArray {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(RefCountedPointerArray) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_5 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 unknown_3[0x1];
    Ref<Object_17> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Length_error_std {
    Ref<Object_14> field_0;
};
static_assert(sizeof(Length_error_std) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_15> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct GunPlatform {
    u32 table;
    Ref<DeviceClass> field_4;
    Ref<DeviceClass> deviceClass_8;
    Object_5 field_C;
    s32 field_18;
    Length_error_std field_1C;
    Ref<Object_14> field_20;
    Ref<DeviceClass> deviceClass_24;
    Object_7 field_28;
    Ref<DeviceClass> deviceClass_38;
    u8 unknown_3C[0xC];
    float field_48;
    u8 unknown_4C[0x40];
    s32 field_8C;
    float field_90;
    float field_94;
};
static_assert(sizeof(GunPlatform) == 0x98);
struct VehicleClass {
    u8 unknown_0[0x80];
    s32 field_80;
    float field_84;
    float field_88;
    float field_8C;
    s32 field_90;
    RefCountedPointerArray field_94;
    u8 unknown_9C[0x4];
    float field_A0;
    float field_A4;
    float width;
    float field_AC;
    float field_B0;
    Ref<Object_21> field_B4;
    float field_B8;
    Ref<GunPlatform> gunPlatform_BC;
    Ref<char> field_C0;
    Ref<char> field_C4;
    Ref<char> field_C8;
    Ref<char> field_CC;
    u8 hasDepthCharges;
    u8 unknown_D1[0x3];
    s32 picture;
    Object_3 field_D8;
    u8 unknown_E4[0x4];
    u32 field_E8;
    u32 field_EC;
    Ref<Object_11> field_F0;
    Ref<Object_11> field_F4;
    Ref<Object_11> field_F8;
    Ref<Object_11> field_FC;
    Ref<Object_11> field_100;
    Ref<Object_11> field_104;
    Ref<Object_11> field_108;
    Ref<Object_13> field_10C;
    GunPlatform field_110;
};
static_assert(sizeof(VehicleClass) == 0x1A8);
struct LuaObject {
    u8 unknown_0[0x14];
};
static_assert(sizeof(LuaObject) == 0x14);
struct PointerArray {
    Ref<Object_25> words;
    Ref<Object_23> kind;
    s32 index;
};
static_assert(sizeof(PointerArray) == 0xC);
struct EffectHandle {
    s32 field_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct DeviceClass {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
    Ref<Object_20> field_8;
};
static_assert(sizeof(DeviceClass) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
    Ref<GunPlatform> gunPlatform_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    Ref<DeviceClass> deviceClass_0;
    u32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_16>> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    Ref<Object_17> field_0;
    Ref<Object_17> field_4;
    Ref<Object_17> field_8;
    u8 unknown_C[0x15];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_17) == 0x24);
struct Object_18 {
    Ref<DeviceClass> deviceClass_0;
    u32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_18> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    Ref<GunPlatform> gunPlatform_0;
    Ref<DeviceClass> deviceClass_4;
    Ref<DeviceClass> deviceClass_8;
    float field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_23 {
    Ref<DeviceClass> deviceClass_0;
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_22 {
    u8 unknown_0[0x1];
    Object_23 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_26 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_25 {
    u8 items_0[4];
    u32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_27 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct PodPointerArray {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PodPointerArray) == 0x4);
struct Object_29 {
    float field_0;
    float field_4;
    String field_8;
    s32 field_10;
};
static_assert(sizeof(Object_29) == 0x14);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct SoundSampleCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleCache) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Frame {   // the stack of the exe from +10 on: called functions see the neighbours, too
    LuaObject luaObject2;
    u8 unknown_24[0x4];
    String string;
    s32 current;
    Ref<VehicleClass> owner;
    LuaObject entryObject;
    String positionName;
    LuaObject soundEfx;
    LuaObject luaObject4;
    LuaObject luaObject5;
    LuaObject luaObject6;
    LuaObject luaObject7;
    LuaObject luaObject8;
    s32 number;
    u8 unknown_D0[0x4];
    s32 state;
    LuaObject itemObject;
    LuaObject listObject;
    String specRole;
    String cockpitMesh;
    CameraPosition camera;
};
static_assert(sizeof(Frame) == 0x15C);
#pragma pack(pop)
}
