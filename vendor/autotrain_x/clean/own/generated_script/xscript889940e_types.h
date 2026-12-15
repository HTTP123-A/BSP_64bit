// xscript889940e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript889940e {
#pragma pack(push, 1)
struct BSP;
struct Entity;
struct LuaObject;
struct Object_5;
struct Object_6;
struct Object_7;
struct MissionLuaVariant;
struct Object_10;
struct Object_9;

struct BSP {
    s32 model;
    s32 order;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(BSP) == 0x20);
struct Entity {
    u8 unknown_0[0x1D8];
    s32 field_1D8;
    u8 field_1DC;
    u8 unknown_1DD[0x3];
};
static_assert(sizeof(Entity) == 0x1E0);
struct LuaObject {
    u16 words;
    u16 field_2;
    Ref<Object_5> kind;
    float index;
    float accuracy20percentRange;
    float tracked;
    float owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x168];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_5) == 0x178);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct MissionLuaVariant {
    Ref<Object_7> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(MissionLuaVariant) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_9 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x18];
    Object_10 field_1C;
};
static_assert(sizeof(Object_9) == 0x28);
#pragma pack(pop)
}
