// xscene951450e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene951450e {
#pragma pack(push, 1)
struct TrafficRecordVector;
struct SceneFile;
struct SceneTokenizer;
struct CString;
struct Object_5;
struct Object_7;
struct EntityIdTable;
struct Object_8;
struct EntityRegistry;
struct VehicleClass;
struct Object_11;
struct RefCountedPointerArray;
struct VehicleClassCFF790;
struct Object_14;
struct TrafficManager;
struct GunPlatform;

struct TrafficRecordVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(TrafficRecordVector) == 0x10);
struct SceneFile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneFile) == 0x4);
struct SceneTokenizer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneTokenizer) == 0x4);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct Object_5 {
    u8 unknown_0[0x21D0];
    Ref<TrafficManager> trafficManager_21D0;
};
static_assert(sizeof(Object_5) == 0x21D4);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct EntityIdTable {
    s32 split00f89a10;
    s32 bank0Base00f89a0c;
    s32 bank0Records00f89a54;
    Object_7 bank1Base00f89a60;
    Object_7 field_1C;
    s32 liveList;
    Ref<Ref<s32>> field_30;
    u8 unknown_34[0x8];
    Ref<s32> field_3C;
    s32 field_40;
    u8 unknown_44[0x8];
    Ref<Object_8> slots;
    s32 freeCount;
};
static_assert(sizeof(EntityIdTable) == 0x54);
struct Object_8 {
    u8 items_0[16];
    Object_7 field_10;
};
static_assert(sizeof(Object_8) == 0x20);
struct EntityRegistry {
    s32 field_0;
    u8 unknown_4[0x48];
    s32 field_4C;
};
static_assert(sizeof(EntityRegistry) == 0x50);
struct VehicleClass {
    s32 vtable;
    u8 unknown_4[0x68];
    s32 field_6C;
};
static_assert(sizeof(VehicleClass) == 0x70);
struct Object_11 {
    u8 unknown_0[0x44];
    u32 field_44;
};
static_assert(sizeof(Object_11) == 0x48);
struct RefCountedPointerArray {
    Ref<Ref<GunPlatform>> field_0;
    s32 field_4;
};
static_assert(sizeof(RefCountedPointerArray) == 0x8);
struct VehicleClassCFF790 {
    u8 unknown_0[0x44];
    u8 field_44;
    u8 unknown_45[0x4F];
    RefCountedPointerArray field_94;
};
static_assert(sizeof(VehicleClassCFF790) == 0x9C);
struct Object_14 {
    Ref<Object_14> field_0;
    u8 unknown_4[0x4];
    Ref<Object_14> field_8;
    u32 field_C;
    u8 unknown_10[0x11];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_14) == 0x24);
struct TrafficManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrafficManager) == 0x4);
struct GunPlatform {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GunPlatform) == 0x4);
#pragma pack(pop)
}
