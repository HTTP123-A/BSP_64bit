// xscene42e630e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene42e630e {
#pragma pack(push, 1)
struct SingletonLifetime;
struct Object_2;
struct SpatialIndex;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct PropertyMap;
struct Object_12;
struct DeviceClass;
struct GunBase;
struct Object_15;
struct WeatherFloatMap;
struct Object_17;
struct SizedStoragePool;
struct Object_19;
struct Object_20;
struct Object_21;

struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_2> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_2 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct Object_4 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 items_0[4];
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u32 items_0[1];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0xE176C3];
    u8 field_E176C8;
    u8 unknown_E176C9[0x3];
};
static_assert(sizeof(Object_8) == 0xE176CC);
struct Object_9 {
    u32 items_0[1];
};
static_assert(sizeof(Object_9) == 0x4);
struct PropertyMap {
    u8 unknown_0[0x4];
    s32 head;
    Ref<String> size[1];
};
static_assert(sizeof(PropertyMap) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct DeviceClass {
    u8 unknown_0[0x44];
    u8 field_44;
    u8 unknown_45[0x3];
};
static_assert(sizeof(DeviceClass) == 0x48);
struct GunBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GunBase) == 0x4);
struct Object_15 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_15) == 0x14);
struct WeatherFloatMap {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(WeatherFloatMap) == 0x8);
struct Object_17 {
    Ref<WeatherFloatMap> weatherFloatMap_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_19 {
    s32 field_0;
    Ref<Object_21> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    s32 field_0;
    Ref<Object_21> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
#pragma pack(pop)
}
