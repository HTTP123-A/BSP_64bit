// xscript945450e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript945450e {
#pragma pack(push, 1)
struct Object_1;
struct LuaObject;
struct Matrix;
struct LuaStateOwner;
struct Object_5;
struct Object_7;
struct SpawnManager;
struct Object_9;
struct Object_11;
struct Object_10;
struct SceneDatabase;
struct Game;

struct Object_1 {
    s32 field_0;
};
static_assert(sizeof(Object_1) == 0x4);
struct LuaObject {
    float words;
    float kind;
    float index;
};
static_assert(sizeof(LuaObject) == 0xC);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_5 {
    u8 unknown_0[0x40];
    Matrix field_40;
    u8 unknown_80[0x40];
    Matrix field_C0;
    u8 unknown_100[0x40];
    Matrix field_140;
    LuaStateOwner field_180;
};
static_assert(sizeof(Object_5) == 0x184);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct SpawnManager {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(SpawnManager) == 0x8);
struct Object_9 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x4];
    Ref<Object_10> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_11 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_10 {
    u8 unknown_0[0xB8];
    Object_11 field_B8;
};
static_assert(sizeof(Object_10) == 0xC0);
struct SceneDatabase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneDatabase) == 0x4);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
#pragma pack(pop)
}
