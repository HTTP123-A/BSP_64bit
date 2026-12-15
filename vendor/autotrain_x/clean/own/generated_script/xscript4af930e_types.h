// xscript4af930e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript4af930e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct WeatherFloatMap;
struct SoldierClass;
struct LuaObject;
struct Object_8;
struct LuaStateOwner;
struct Game;
struct WreckClass;
struct EffectHandle;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct LuaMachine;

struct Object_1 {
    u8 unknown_0[0x644];
    s32 field_644;
    u8 unknown_648[0x13C0];
    Ref<Object_2> field_1A08;
};
static_assert(sizeof(Object_1) == 0x1A0C);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct WeatherFloatMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeatherFloatMap) == 0x4);
struct SoldierClass {
    u8 unknown_0[0x28];
    WeatherFloatMap field_28;
};
static_assert(sizeof(SoldierClass) == 0x2C);
struct LuaObject {
    u32 table;
    Ref<LuaObject> kind;
    Ref<LuaObject> index;
};
static_assert(sizeof(LuaObject) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<LuaObject> luaObject_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Game {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x63F];
    s32 running;
    u8 unknown_648[0x12E8];
    Object_8 field_1930;
    u8 unknown_193C[0xD0];
    LuaStateOwner lua;
};
static_assert(sizeof(Game) == 0x1A10);
struct WreckClass {
    u8 unknown_0[0x2C];
    float field_2C;
    float field_30;
    Ref<Object_12> field_34;
    Ref<Object_12> field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(WreckClass) == 0x54);
struct EffectHandle {
    Ref<LuaObject> luaObject_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    Ref<Object_16> field_0;
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_20> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<LuaObject> luaObject_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
#pragma pack(pop)
}
