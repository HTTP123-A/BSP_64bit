// xai70d100e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai70d100e {
#pragma pack(push, 1)
struct Object_3;
struct Object_2;
struct UnitGroup;
struct Object_4;
struct Observer;
struct ShipClass;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;

struct Object_3 {
    float field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    float field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_2 {
    Ref<Observer> observer_0;
    float field_4;
    u8 unknown_8[0x8];
    Object_3 field_10;
    u8 unknown_24[0xC];
    float field_30;
    u32 field_34;
};
static_assert(sizeof(Object_2) == 0x38);
struct UnitGroup {
    u32 table;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
    Object_2 field_18;
    u8 unknown_50[0x4A8];
    s32 memberCount;
    s32 field_4FC;
    s32 field_500;
    float field_504;
};
static_assert(sizeof(UnitGroup) == 0x508);
struct Object_4 {
    float field_0;
    u8 unknown_4[0x30];
    u32 field_34;
};
static_assert(sizeof(Object_4) == 0x38);
struct Observer {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x58];
    u8 field_5D;
    u8 unknown_5E[0x226];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
    u8 unknown_288[0x2B0];
    Ref<ShipClass> shipClass_538;
};
static_assert(sizeof(Observer) == 0x53C);
struct ShipClass {
    u8 unknown_0[0x500];
    float topSpeed;
};
static_assert(sizeof(ShipClass) == 0x504);
struct Object_7 {
    u8 items_0[52];
    u32 field_34;
};
static_assert(sizeof(Object_7) == 0x38);
struct Object_8 {
    u8 unknown_0[0x3D0];
    Ref<Object_9> field_3D0;
    u8 unknown_3D4[0x164];
    Ref<Object_11> field_538;
};
static_assert(sizeof(Object_8) == 0x53C);
struct Object_9 {
    u8 unknown_0[0x538];
    Ref<Object_10> field_538;
};
static_assert(sizeof(Object_9) == 0x53C);
struct Object_10 {
    u8 unknown_0[0x188];
    float field_188;
};
static_assert(sizeof(Object_10) == 0x18C);
struct Object_11 {
    u8 unknown_0[0x500];
    float field_500;
};
static_assert(sizeof(Object_11) == 0x504);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_12) == 0x18);
#pragma pack(pop)
}
