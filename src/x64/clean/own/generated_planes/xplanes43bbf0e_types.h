// xplanes43bbf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes43bbf0e {
#pragma pack(push, 1)
struct Entity;
struct Object_3;
struct Renderer;
struct Object_4;
struct Object_9;
struct PlaneSet;
struct Camera;
struct Object_12;
struct ObjectHandle;
struct WeatherFloatMap;
struct WeatherConfig;
struct LuaObject;
struct LuaStateOwner;
struct SizedStoragePool;
struct Object_20;
struct Object_21;

struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Renderer {
    u8 unknown_0[0x190C];
    Object_3 items_190C[1];
    u8 unknown_191C[0xD0];
    u32 field_19EC;
    u32 field_19F0;
    u8 unknown_19F4[0x1C];
    Ref<Object_21> field_1A10;
};
static_assert(sizeof(Renderer) == 0x1A14);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_9 {
    float field_0;
    u8 unknown_4[0x10];
    u32 field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct PlaneSet {
    u8 unknown_0[0x8];
    Object_9 field_8;
    u8 unknown_20[0x120];
    s32 count;
};
static_assert(sizeof(PlaneSet) == 0x144);
struct Camera {
    u8 unknown_0[0x2F0];
    u32 state;
    PlaneSet planes;
};
static_assert(sizeof(Camera) == 0x438);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_12) == 0x18);
struct ObjectHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObjectHandle) == 0x4);
struct WeatherFloatMap {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(WeatherFloatMap) == 0xC);
struct WeatherConfig {
    s32 nativeVtable00;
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
    String field_2C;
    float field_34;
    WeatherFloatMap field_38;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    WeatherFloatMap field_5C;
    WeatherFloatMap field_68;
    float field_74;
    float field_78;
};
static_assert(sizeof(WeatherConfig) == 0x7C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_20 {
    u8 unknown_0[0x1ED4];
    s32 field_1ED4;
};
static_assert(sizeof(Object_20) == 0x1ED8);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
#pragma pack(pop)
}
