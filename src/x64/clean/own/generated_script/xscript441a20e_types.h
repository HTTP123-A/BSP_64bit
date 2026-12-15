// xscript441a20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript441a20e {
#pragma pack(push, 1)
struct LuaObjectVector;
struct LuaReader;
struct Object_3;
struct Bad_alloc_std;
struct Object_5;
struct LuaObject;
struct GunBase;
struct Object_8;
struct Object_9;
struct TimeOfDay;
struct Object_12;
struct DialogRegistry;
struct Object_13;
struct Object_14;
struct DepthOfField;
struct Object_17;
struct Object_18;
struct ShakeChannel;
struct Object_19;
struct Math;
struct ShakeList;
struct Object_22;
struct LuaStateOwner;
struct Game;
struct MissionLuaHost;

struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct LuaReader {
    s32 vtable;
    LuaObjectVector field_4;
};
static_assert(sizeof(LuaReader) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct LuaObject {
    u8 unknown_0[0x14];
    u8 owned;
    u8 unknown_15[0x3];
    Ref<Object_5> accuracy50percentRange;
};
static_assert(sizeof(LuaObject) == 0x1C);
struct GunBase {
    u8 unknown_0[0xC0];
    Ref<Object_9> field_C0;
    u8 unknown_C4[0x2C8];
    u32 field_38C;
};
static_assert(sizeof(GunBase) == 0x390);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct TimeOfDay {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(TimeOfDay) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct DialogRegistry {
    u8 unknown_0[0x1C];
    Object_12 field_1C;
};
static_assert(sizeof(DialogRegistry) == 0x24);
struct Object_13 {
    Ref<Object_12> field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<Object_14> field_0;
};
static_assert(sizeof(Object_14) == 0x4);
struct DepthOfField {
    u8 unknown_0[0x14];
    float field_14;
    u8 unknown_18[0x4];
    float field_1C;
};
static_assert(sizeof(DepthOfField) == 0x20);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_17) == 0x14);
struct Object_18 {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    float field_14;
    u8 unknown_18[0x4];
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_18) == 0x2C);
struct ShakeChannel {
    u8 values00[56];
    Object_17 field_38;
    u8 unknown_4C[0x1C];
    float field_68;
};
static_assert(sizeof(ShakeChannel) == 0x6C);
struct Object_19 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_19) == 0x1C);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct ShakeList {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    s32 field_8;
};
static_assert(sizeof(ShakeList) == 0xC);
struct Object_22 {
    Ref<Object_22> field_0;
    u8 unknown_4[0x4];
    ShakeChannel field_8;
};
static_assert(sizeof(Object_22) == 0x74);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Game {
    u8 unknown_0[0x1A08];
    Ref<MissionLuaHost> scriptHost;
    LuaStateOwner lua;
};
static_assert(sizeof(Game) == 0x1A10);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
#pragma pack(pop)
}
