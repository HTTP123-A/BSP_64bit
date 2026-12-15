// xphysics4089e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysics4089e0e {
#pragma pack(push, 1)
struct Object_2;
struct LegacySboString;
struct Exception_std;
struct Plane;
struct PlaneChaseCamera;
struct Observer;
struct Vector3f;
struct Matrix;
struct AirfieldCamera;
struct Object_10;
struct PlaneCockpitCamera;

struct Object_2 {
    u8 items_0[1];
};
static_assert(sizeof(Object_2) == 0x1);
struct LegacySboString {
    u8 unknown_0[0x4];
    Object_2 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Plane {
    u8 unknown_0[0x900];
    s32 field_900;
};
static_assert(sizeof(Plane) == 0x904);
struct PlaneChaseCamera {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0x364];
    s32 field_378;
    u8 unknown_37C[0xC];
    Ref<Observer> observer_388;
    u8 unknown_38C[0x10];
    float field_39C;
    float field_3A0;
    float field_3A4;
    float field_3A8;
    u8 unknown_3AC[0x4];
    float field_3B0;
    float field_3B4;
    float field_3B8;
    float field_3BC;
    float field_3C0;
    u8 unknown_3C4[0x10];
    float field_3D4;
    float field_3D8;
    float field_3DC;
    float field_3E0;
    float field_3E4;
    float field_3E8;
    float field_3EC;
    u8 field_3F0;
    u8 unknown_3F1[0x3];
    float field_3F4;
    s32 field_3F8;
};
static_assert(sizeof(PlaneChaseCamera) == 0x3FC);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct AirfieldCamera {
    u8 unknown_0[0x2B8];
    Matrix field_2B8;
};
static_assert(sizeof(AirfieldCamera) == 0x2BC);
struct Object_10 {
    u8 unknown_0[0x7C];
    s32 field_7C;
};
static_assert(sizeof(Object_10) == 0x80);
struct PlaneCockpitCamera {
    u8 unknown_0[0x74];
    u32 field_74;
    u8 unknown_78[0x240];
    Matrix field_2B8;
    u8 unknown_2BC[0x12C];
    u32 field_3E8;
};
static_assert(sizeof(PlaneCockpitCamera) == 0x3EC);
#pragma pack(pop)
}
