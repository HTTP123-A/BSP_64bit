// xnetwork74ced0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork74ced0e {
#pragma pack(push, 1)
struct SessionMessage;
struct SimObject;
struct Matrix;
struct LandVehicle;
struct Object_6;
struct Object_7;
struct Object_9;
struct MetricsSystem;
struct SizedStoragePool;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    String name;
};
static_assert(sizeof(SessionMessage) == 0x20);
struct SimObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SimObject) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct LandVehicle {
    u8 unknown_0[0x310];
    SimObject field_310;
    u8 unknown_314[0x360];
    Matrix field_674;
};
static_assert(sizeof(LandVehicle) == 0x678);
struct Object_6 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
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
static_assert(sizeof(Object_7) == 0x40);
struct Object_9 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_9) == 0x8);
struct MetricsSystem {
    u8 unknown_0[0x1CE];
    u8 items_1CE[5];
    u8 unknown_1D3[0x1];
};
static_assert(sizeof(MetricsSystem) == 0x1D4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
