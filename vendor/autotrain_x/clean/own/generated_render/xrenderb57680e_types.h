// xrenderb57680e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb57680e {
#pragma pack(push, 1)
struct ShaderConstantRow;
struct Object_3;
struct ShaderConstantRows;
struct Object_5;
struct Object_6;
struct ShaderStateDefinitionArray;
struct ShaderStateDefinition;
struct Object_8;
struct ShaderStatePairs;
struct LuaObject;
struct ShaderStateDefinitions;
struct Object_13;
struct ShaderConstants;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct RendererWorkerRecord;
struct Object_20;

struct ShaderConstantRow {
    s32 definition;
    String name;
    s32 dimension8;
    s32 dimensionC;
    s32 arrayCount;
    s32 registerIndex;
};
static_assert(sizeof(ShaderConstantRow) == 0x1C);
struct Object_3 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct ShaderConstantRows {
    Ref<Object_5> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ShaderConstantRows) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    u8 items_4[28];
};
static_assert(sizeof(Object_5) == 0x20);
struct Object_6 {
    u8 unknown_0[0x3];
    s32 field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_6) == 0x8);
struct ShaderStateDefinitionArray {
    Ref<Object_8> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ShaderStateDefinitionArray) == 0xC);
struct ShaderStateDefinition {
    s32 field_0;
    u8 unknown_4[0xC];
};
static_assert(sizeof(ShaderStateDefinition) == 0x10);
struct Object_8 {
    ShaderStateDefinition items_0[1];
};
static_assert(sizeof(Object_8) == 0x10);
struct ShaderStatePairs {
    u8 unknown_0[0x1];
    u8 items_1[7];
    s32 field_8;
};
static_assert(sizeof(ShaderStatePairs) == 0xC);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct ShaderStateDefinitions {
    s32 field_0;
    ShaderStateDefinitionArray field_4;
    ShaderStateDefinitionArray field_10;
    ShaderStateDefinitionArray field_1C;
};
static_assert(sizeof(ShaderStateDefinitions) == 0x28);
struct Object_13 {
    s32 field_0;
    String field_4;
    u8 field_C;
    u8 unknown_D[0x3];
    Ref<LuaObject> luaObject_10;
    Ref<LuaObject> luaObject_14;
    String field_18;
    Ref<LuaObject> luaObject_20;
    Ref<ShaderStatePairs> shaderStatePairs_24;
    Ref<ShaderStatePairs> shaderStatePairs_28;
};
static_assert(sizeof(Object_13) == 0x2C);
struct ShaderConstants {
    u8 unknown_0[0x4];
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(ShaderConstants) == 0xC);
struct Object_15 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_17) == 0x20);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x8];
    s32 field_1C;
};
static_assert(sizeof(Object_18) == 0x20);
struct RendererWorkerRecord {
    u8 unknown_0[0x44];
    u8 field_44;
    u8 field_45;
    u8 unknown_46[0x6];
    Ref<Object_20> field_4C;
    s32 field_50;
};
static_assert(sizeof(RendererWorkerRecord) == 0x54);
struct Object_20 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_20) == 0x1C);
#pragma pack(pop)
}
