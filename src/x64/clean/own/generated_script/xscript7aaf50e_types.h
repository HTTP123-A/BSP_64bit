// xscript7aaf50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript7aaf50e {
#pragma pack(push, 1)
struct LuaObject;
struct ParatrooperClass;
struct SizedStoragePool;
struct PlaneSquadron;
struct VehicleClass;
struct Object_7;
struct LandConvoy;
struct LuaReader;
struct ScenePropertyBag;
struct Object_11;
struct Object_12;
struct BSP;
struct RaceRecord;
struct SensorEntryList;
struct SensorGuiRangeList;
struct SensorClassTable;
struct Object_18;
struct Object_19;
struct RocketClass;

struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    Ref<char> tracked;
};
static_assert(sizeof(LuaObject) == 0x14);
struct ParatrooperClass {
    u8 unknown_0[0xD8];
    u32 field_D8;
    u32 field_DC;
    u32 field_E0;
    u32 field_E4;
    u32 field_E8;
    s32 field_EC;
    u32 field_F0;
    u8 unknown_F4[0x4];
    float field_F8;
    u32 field_FC;
};
static_assert(sizeof(ParatrooperClass) == 0x100);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct PlaneSquadron {
    u8 unknown_0[0x30];
    s32 descriptor;
    u8 unknown_34[0x40];
    u32 localPose;
    u8 unknown_78[0x48];
    s32 scene;
    u8 unknown_C4[0x90];
    String name;
    u8 unknown_15C[0x200];
    s32 field_35C;
    u8 unknown_360[0x4];
    s32 field_364;
    u8 unknown_368[0x60];
    s32 field_3C8;
    s32 field_3CC;
    Ref<Object_12> carrier[1];
    u8 unknown_3D4[0x18];
    u8 field_3EC;
    u8 unknown_3ED[0x3];
};
static_assert(sizeof(PlaneSquadron) == 0x3F0);
struct VehicleClass {
    u32 table;
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(VehicleClass) == 0x14);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct LandConvoy {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandConvoy) == 0x4);
struct LuaReader {
    u8 unknown_0[0x14];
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
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    Ref<BSP> bsp_54;
};
static_assert(sizeof(LuaReader) == 0x58);
struct ScenePropertyBag {
    u8 unknown_0[0x110];
    s32 field_110;
    u8 unknown_114[0x8];
    float field_11C;
    s32 field_120;
};
static_assert(sizeof(ScenePropertyBag) == 0x124);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0xC0];
    s32 field_C0;
    u8 unknown_C4[0x90];
    String field_154;
    u8 unknown_15C[0x878];
    Ref<PlaneSquadron> planeSquadron_9D4;
    s32 field_9D8;
};
static_assert(sizeof(Object_12) == 0x9DC);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct RaceRecord {
    u8 unknown_0[0x8];
    String field_8;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(RaceRecord) == 0x20);
struct SensorEntryList {
    s32 field_0;
    Ref<char> field_4;
    Ref<char> field_8;
};
static_assert(sizeof(SensorEntryList) == 0xC);
struct SensorGuiRangeList {
    u8 unknown_0[0x60];
};
static_assert(sizeof(SensorGuiRangeList) == 0x60);
struct SensorClassTable {
    u8 unknown_0[0x8];
    SensorEntryList items_8[1];
    u8 unknown_14[0x48];
    SensorGuiRangeList items_5C[1];
};
static_assert(sizeof(SensorClassTable) == 0xBC);
struct Object_18 {
    Ref<char> field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    float field_8;
    float field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    Ref<char> field_1C;
    LuaObject field_20;
    float field_34;
    u8 field_38;
    u8 unknown_39[0x3];
    LuaObject field_3C;
    LuaObject field_50;
    LuaObject field_64;
    LuaObject field_78;
    LuaObject field_8C;
    LuaObject field_A0;
    LuaObject field_B4;
    LuaObject field_C8;
    LuaObject field_DC;
    LuaObject field_F0;
    u32 field_104;
};
static_assert(sizeof(Object_18) == 0x108);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<char> field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct RocketClass {
    u8 unknown_0[0xD8];
    float field_D8;
    float field_DC;
    float field_E0;
    u8 field_E4;
    u8 unknown_E5[0x3];
};
static_assert(sizeof(RocketClass) == 0xE8);
#pragma pack(pop)
}
