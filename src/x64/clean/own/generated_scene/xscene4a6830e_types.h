// xscene4a6830e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4a6830e {
#pragma pack(push, 1)
struct UnitTraffic;
struct Object_2;
struct TrafficRecord;
struct Object_3;
struct Object_5;
struct UnitPathRuntime;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct SoldierRegistryNode;
struct Game;
struct Math;
struct Object_15;
struct World;
struct MissionEntityLock;
struct LinkedList;
struct Object_19;
struct SceneRecordList;
struct Object_21;
struct Object_22;
struct Object_23;
struct Library;
struct Object_25;

struct UnitTraffic {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x10];
    u32 field_1C;
};
static_assert(sizeof(UnitTraffic) == 0x20);
struct Object_2 {
    u8 unknown_0[0x538];
    Ref<Object_5> field_538;
    u8 unknown_53C[0xC40];
    Ref<s32> field_117C;
};
static_assert(sizeof(Object_2) == 0x1180);
struct TrafficRecord {
    Ref<Object_8> unit;
};
static_assert(sizeof(TrafficRecord) == 0x4);
struct Object_3 {
    Ref<UnitPathRuntime> unitPathRuntime_0;
    u32 field_4;
    u8 unknown_8[0x4];
    TrafficRecord field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x40];
    s32 field_58;
};
static_assert(sizeof(Object_3) == 0x5C);
struct Object_5 {
    u8 unknown_0[0x6E0];
    s32 field_6E0;
    s32 field_6E4;
    u8 unknown_6E8[0x18];
    s32 field_700;
    s32 field_704;
};
static_assert(sizeof(Object_5) == 0x708);
struct UnitPathRuntime {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitPathRuntime) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4C];
    s32 field_4C;
};
static_assert(sizeof(Object_7) == 0x50);
struct Object_8 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_10> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    Ref<UnitPathRuntime> unitPathRuntime_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct SoldierRegistryNode {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    String field_C;
    u8 unknown_14[0x4];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(SoldierRegistryNode) == 0x1C);
struct Game {
    u8 unknown_0[0x711C];
    float box;
    float field_7120;
    float field_7124;
    float field_7128;
    float field_712C;
    float field_7130;
};
static_assert(sizeof(Game) == 0x7134);
struct Math {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Math) == 0xC);
struct Object_15 {
    float field_0;
    float field_4;
    Math field_8;
    float field_14;
    Math field_18;
    float field_24;
    Vec3 field_28;
    Vec3 field_34;
    Vec3 field_40;
};
static_assert(sizeof(Object_15) == 0x4C);
struct World {
    u8 unknown_0[0x711C];
    float field_711C;
    float field_7120;
    float field_7124;
    float field_7128;
    float field_712C;
    float field_7130;
};
static_assert(sizeof(World) == 0x7134);
struct MissionEntityLock {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(MissionEntityLock) == 0x8);
struct LinkedList {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(LinkedList) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct SceneRecordList {
    s32 field_0;
    Ref<Object_21> field_4;
    Ref<Object_23> field_8;
};
static_assert(sizeof(SceneRecordList) == 0xC);
struct Object_21 {
    Ref<Object_23> field_0;
    Ref<Object_21> field_4;
    Ref<Object_22> field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Library {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Library) == 0x4);
struct Object_25 {
    Ref<Library> library_0;
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
#pragma pack(pop)
}
