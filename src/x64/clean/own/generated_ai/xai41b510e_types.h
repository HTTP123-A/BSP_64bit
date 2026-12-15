// xai41b510e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai41b510e {
#pragma pack(push, 1)
struct AvoidZoneGroup;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct AvoidZoneLayer;
struct Geometry;
struct AvoidZone;
struct ScenePath;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Entity;
struct Object_17;
struct AvoidZoneRegistry;
struct Object_18;
struct Object_19;
struct BSP;

struct AvoidZoneGroup {
    s32 scalarDelete;
    Ref<Object_2> colour;
    u32 names;
    u32 temporary;
    s32 field_10;
};
static_assert(sizeof(AvoidZoneGroup) == 0x14);
struct Object_2 {
    Ref<AvoidZone> avoidZone_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct AvoidZoneLayer {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x4];
    float field_10;
    u8 unknown_14[0x8];
    Ref<u8> field_1C;
};
static_assert(sizeof(AvoidZoneLayer) == 0x20);
struct Geometry {
    float field_0;
};
static_assert(sizeof(Geometry) == 0x4);
struct AvoidZone {
    Ref<Ref<Object_12>> corners;
    u32 count;
    u32 lo;
    s32 field_C;
    Ref<Object_14> hi;
    Geometry low;
    float field_18;
    float high;
    float field_20;
};
static_assert(sizeof(AvoidZone) == 0x24);
struct ScenePath {
    u8 unknown_0[0x8];
    s32 slots;
    s32 field_C;
    u8 unknown_10[0x4];
    Ref<BSP> bsp_14;
};
static_assert(sizeof(ScenePath) == 0x18);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_12) == 0x24);
struct Object_13 {
    u8 unknown_0[0x711C];
    float field_711C;
    float field_7120;
    float field_7124;
    float field_7128;
    float field_712C;
    float field_7130;
};
static_assert(sizeof(Object_13) == 0x7134);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Entity {
    u8 unknown_0[0x54];
    s32 side;
};
static_assert(sizeof(Entity) == 0x58);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct AvoidZoneRegistry {
    u8 unknown_0[0x4];
    Object_17 field_4;
    s32 size;
};
static_assert(sizeof(AvoidZoneRegistry) == 0x10);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Ref<Object_18>> field_4;
    Ref<Object_19> field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x14];
    float field_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
#pragma pack(pop)
}
