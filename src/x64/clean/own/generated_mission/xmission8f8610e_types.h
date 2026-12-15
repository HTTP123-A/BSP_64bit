// xmission8f8610e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission8f8610e {
#pragma pack(push, 1)
struct Matrix;
struct SpawnRefFrame;
struct Object_3;
struct Observer;
struct Object_5;
struct LuaObject;
struct Object_7;
struct LuaStateOwner;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;

struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct SpawnRefFrame {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
    Matrix field_18;
};
static_assert(sizeof(SpawnRefFrame) == 0x1C);
struct Object_3 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
    u32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct Observer {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
};
static_assert(sizeof(Observer) == 0xD0);
struct Object_5 {
    u32 table;
    float field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<Object_5> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_10 {
    float items_0[1];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    float field_0;
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    float field_0;
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<Object_13> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_13> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_16> field_0;
    Ref<Object_16> field_4;
    Ref<Object_16> field_8;
    s32 field_C;
    u8 unknown_10[0xD];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_16) == 0x20);
struct Object_17 {
    s32 field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_18) == 0x8);
#pragma pack(pop)
}
