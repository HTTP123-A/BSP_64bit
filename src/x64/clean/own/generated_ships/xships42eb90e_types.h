// xships42eb90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships42eb90e {
#pragma pack(push, 1)
struct SubmarineCamera;
struct Object_2;
struct Matrix;
struct Object_5;
struct ShipCamera;
struct Observer;

struct SubmarineCamera {
    u8 unknown_0[0x404];
    u8 field_404;
    u8 unknown_405[0x3];
};
static_assert(sizeof(SubmarineCamera) == 0x408);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_5 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_5) == 0x18);
struct ShipCamera {
    u8 unknown_0[0x74];
    u32 field_74;
    u8 unknown_78[0x240];
    Matrix field_2B8;
    u8 unknown_2BC[0xE4];
    u8 field_3A0;
    u8 unknown_3A1[0x3];
    float field_3A4;
    float field_3A8;
    u8 unknown_3AC[0x4];
    Object_5 field_3B0;
    u8 unknown_3C8[0xC];
    float field_3D4;
    u8 field_3D8;
    u8 unknown_3D9[0x7];
    float field_3E0;
    float field_3E4;
    s32 field_3E8;
};
static_assert(sizeof(ShipCamera) == 0x3EC);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
#pragma pack(pop)
}
