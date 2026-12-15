// xshared425b80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared425b80e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct SizedStoragePool;
struct Object_5;
struct BitCursor;
struct Object_7;
struct Object_8;
struct GlobalConfigOwner;
struct Vector3f;
struct CameraMover;
struct Matrix;

struct Object_1 {
    Ref<Object_2> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    u8 items_0[8];
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_7 {
    u8 field_0;
};
static_assert(sizeof(Object_7) == 0x1);
struct Object_8 {
    u8 unknown_0[0x3];
    Object_7 field_3;
    u8 unknown_4[0x4];
};
static_assert(sizeof(Object_8) == 0x8);
struct GlobalConfigOwner {
    s32 native;
};
static_assert(sizeof(GlobalConfigOwner) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct CameraMover {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraMover) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
#pragma pack(pop)
}
