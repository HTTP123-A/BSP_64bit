// xscene4969d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4969d0e {
#pragma pack(push, 1)
struct Object_2;
struct Length_error_std;
struct PathRuntime;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct SizedStoragePool;
struct Matrix;
struct TempAddedAnim;
struct Object_12;
struct AnimClass;
struct Object_14;
struct Object_15;
struct Library;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_22;
struct TrafficRecordOwner;
struct Object_24;
struct Object_23;
struct MissionEntity;
struct Object_26;
struct Object_28;
struct WeatherFloatMap;
struct TrafficRecord;
struct Object_31;
struct ScenePropertyBag;
struct EnumSymbol;
struct Object_34;
struct Object_35;
struct Object_37;
struct TrafficCellTree;
struct CriticalSection;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct TrafficManager;
struct LuaObject;
struct Traffic;
struct EnumTable;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct PathRuntime {
    u8 unknown_0[0x18];
    float field_18;
    u8 unknown_1C[0x50];
    Object_2 field_6C;
    Length_error_std field_78;
    s32 field_80;
    u8 unknown_84[0x4];
    s32 field_88;
};
static_assert(sizeof(PathRuntime) == 0x8C);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    s32 field_0;
    Ref<Object_2> field_4;
    Ref<Object_2> field_8;
    u8 unknown_C[0x4];
    Ref<Object_2> field_10;
    Ref<Object_8> field_14;
    u8 unknown_18[0x4];
    Ref<Object_8> field_1C;
    u8 unknown_20[0x4];
    Ref<Object_6> field_24;
    u8 unknown_28[0x4];
    Ref<Object_6> field_2C;
};
static_assert(sizeof(Object_5) == 0x30);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    Ref<Object_6> field_0;
    Ref<Ref<Object_7>> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Ref<Object_8>> field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct TempAddedAnim {
    u8 unknown_0[0x1];
    SizedStoragePool field_1;
    u8 unknown_5[0x1B];
    Ref<Object_15> field_20;
    s32 field_24;
    Matrix field_28;
    u8 unknown_2C[0x3C];
    float field_68;
    float field_6C;
    float field_70;
};
static_assert(sizeof(TempAddedAnim) == 0x74);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct AnimClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AnimClass) == 0x4);
struct Object_14 {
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
static_assert(sizeof(Object_14) == 0x40);
struct Object_15 {
    u8 unknown_0[0x28];
    float field_28;
};
static_assert(sizeof(Object_15) == 0x2C);
struct Library {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Library) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    Ref<Object_17> field_0;
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    Ref<Object_23> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct TrafficRecordOwner {
    s32 field_0;
    u8 unknown_4[0x1C];
    Object_22 field_20;
};
static_assert(sizeof(TrafficRecordOwner) == 0x30);
struct Object_24 {
    u8 unknown_0[0x4C];
    u32 field_4C;
};
static_assert(sizeof(Object_24) == 0x50);
struct Object_23 {
    u8 unknown_0[0x10];
    Object_24 field_10;
};
static_assert(sizeof(Object_23) == 0x60);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4C];
    u32 field_4C;
};
static_assert(sizeof(Object_26) == 0x50);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct WeatherFloatMap {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(WeatherFloatMap) == 0xC);
struct TrafficRecord {
    u8 unknown_0[0x4];
    s32 timer108;
    s32 dir10c;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    s32 heading118;
    float distance11c;
    float weight120;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    Object_28 field_34;
    WeatherFloatMap field_40;
};
static_assert(sizeof(TrafficRecord) == 0x4C);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_31) == 0x10);
struct ScenePropertyBag {
    s32 field_0;
    Ref<Object_34> field_4;
};
static_assert(sizeof(ScenePropertyBag) == 0x8);
struct EnumSymbol {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EnumSymbol) == 0x4);
struct Object_34 {
    u8 unknown_0[0x8];
    Ref<Object_35> field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    float field_C;
};
static_assert(sizeof(Object_35) == 0x10);
struct Object_37 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_37) == 0x10);
struct TrafficCellTree {
    s32 field_0;
    u8 unknown_4[0x20];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x4];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    u8 unknown_40[0x8];
    Object_37 field_48;
    u32 field_58;
    u8 unknown_5C[0x24];
    u32 field_80;
};
static_assert(sizeof(TrafficCellTree) == 0x84);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_40) == 0xC);
struct Object_41 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_41) == 0xC);
struct Object_42 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_42) == 0xC);
struct Object_43 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_43) == 0xC);
struct Object_44 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_44) == 0xC);
struct TrafficManager {
    s32 field_0;
    CriticalSection field_4;
    Ref<Object_12> field_8;
    u8 unknown_C[0x4];
    Object_40 field_10;
    Object_41 field_1C;
    Object_42 field_28;
    Object_43 field_34;
    Object_44 field_40;
    Object_44 field_4C;
};
static_assert(sizeof(TrafficManager) == 0x58);
struct LuaObject {
    float words;
    float kind;
    float index;
    s32 accuracy20percentRange;
    s32 tracked;
};
static_assert(sizeof(LuaObject) == 0x14);
struct Traffic {
    u8 unknown_0[0xC];
    Ref<TrafficManager> trafficManager_C;
};
static_assert(sizeof(Traffic) == 0x10);
struct EnumTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EnumTable) == 0x4);
#pragma pack(pop)
}
