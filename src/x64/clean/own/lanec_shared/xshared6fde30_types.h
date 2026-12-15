// xshared6fde30_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared6fde30 {
#pragma pack(push, 1)
struct TurningGunBase;
struct Gun;
struct SingleTurningGun;
struct DepthChargeLauncher;
struct Matrix;
struct Object_6;
struct Object_7;
struct UnitInstance;
struct DummySubmarine;
struct DummySubmarineClass;
struct Object_12;
struct LuaObject;
struct VehicleClass;

struct TurningGunBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TurningGunBase) == 0x4);
struct Gun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Gun) == 0x4);
struct SingleTurningGun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SingleTurningGun) == 0x4);
struct DepthChargeLauncher {
    u8 unknown_0[0x3F4];
    Ref<Object_6> field_3F4;
    u8 unknown_3F8[0x54];
    s32 field_44C;
};
static_assert(sizeof(DepthChargeLauncher) == 0x450);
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
    u8 unknown_28[0x4];
    float w2;
    float place;
    float field_34;
    float field_38;
};
static_assert(sizeof(Matrix) == 0x3C);
struct Object_6 {
    u8 unknown_0[0xD0];
    float field_D0;
};
static_assert(sizeof(Object_6) == 0xD4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct DummySubmarine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DummySubmarine) == 0x4);
struct DummySubmarineClass {
    u8 unknown_0[0xA0];
    String field_A0;
    u8 unknown_A8[0x30];
    u32 field_D8;
    s32 field_DC;
};
static_assert(sizeof(DummySubmarineClass) == 0xE0);
struct Object_12 {
    u8 unknown_0[0x314];
    Ref<DummySubmarineClass> dummySubmarineClass_314;
};
static_assert(sizeof(Object_12) == 0x318);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    float owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
#pragma pack(pop)
}
