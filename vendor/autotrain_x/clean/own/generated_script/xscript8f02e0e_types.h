// xscript8f02e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8f02e0e {
#pragma pack(push, 1)
struct ScenePropertyDecl;
struct Object_4;
struct SceneEnum;
struct Object_5;
struct LuaObject;
struct Object_7;
struct SizedStoragePool;
struct Matrix;
struct SpawnRefFrame;
struct Object_11;
struct Observer;

struct ScenePropertyDecl {
    u8 unknown_0[0x118];
    s32 field_118;
};
static_assert(sizeof(ScenePropertyDecl) == 0x11C);
struct Object_4 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_4) == 0x8);
struct SceneEnum {
    u8 unknown_0[0x114];
    String field_114;
    u8 items_11C[5];
    u8 unknown_121[0x3];
};
static_assert(sizeof(SceneEnum) == 0x124);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct SpawnRefFrame {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
    Matrix field_18;
};
static_assert(sizeof(SpawnRefFrame) == 0x1C);
struct Object_11 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
    u32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
#pragma pack(pop)
}
