// xships42dc20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships42dc20e {
#pragma pack(push, 1)
struct Matrix;
struct ShipCamera;
struct Object_4;
struct Object_3;
struct Observer;
struct Object_6;
struct ShipCaptainCamera;
struct Object_8;

struct Matrix {
    u8 unknown_0[0xCC];
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    u8 unknown_E4[0x4];
    u8 field_E8;
    u8 unknown_E9[0x3];
    float field_EC;
    float field_F0;
    u8 unknown_F4[0x40];
    float field_134;
    float field_138;
};
static_assert(sizeof(Matrix) == 0x13C);
struct ShipCamera {
    u8 unknown_0[0x2B8];
    Matrix field_2B8;
};
static_assert(sizeof(ShipCamera) == 0x3F4);
struct Object_4 {
    u8 unknown_0[0xCC];
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    u8 unknown_E4[0x4];
    u8 field_E8;
    u8 unknown_E9[0x3];
    float field_EC;
    float field_F0;
    u8 unknown_F4[0x40];
    float field_134;
    float field_138;
};
static_assert(sizeof(Object_4) == 0x13C);
struct Object_3 {
    u8 unknown_0[0x2B8];
    Object_4 field_2B8;
};
static_assert(sizeof(Object_3) == 0x3F4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_6 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct ShipCaptainCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipCaptainCamera) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
#pragma pack(pop)
}
