// xscene8f8530e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8f8530e {
#pragma pack(push, 1)
struct Matrix;
struct SpawnRefFrame;
struct Observer;
struct Object_4;
struct Object_5;
struct Object_6;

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
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_4 {
    float field_0;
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
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_4) == 0x40);
struct Object_5 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
