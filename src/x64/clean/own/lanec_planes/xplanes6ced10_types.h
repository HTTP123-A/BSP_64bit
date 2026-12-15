// xplanes6ced10_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes6ced10 {
#pragma pack(push, 1)
struct AirOpsSite;
struct ElevatorPlatform;
struct MotherShipSite;
struct Object_4;
struct Observer;
struct ObserverMember;
struct Plane;
struct Object_8;
struct AirFieldLockSingleton;
struct SessionMessageRoot;
struct MotherShip;
struct BSP;
struct Battleship;

struct AirOpsSite {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(AirOpsSite) == 0x18);
struct ElevatorPlatform {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ElevatorPlatform) == 0x4);
struct MotherShipSite {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
    u8 unknown_18[0x2C];
    ElevatorPlatform field_44;
    u8 unknown_48[0x70];
    s32 field_B8;
};
static_assert(sizeof(MotherShipSite) == 0xBC);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct ObserverMember {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObserverMember) == 0x18);
struct Plane {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Plane) == 0x4);
struct Object_8 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_8) == 0x1FE8);
struct AirFieldLockSingleton {
    s32 field_0;
};
static_assert(sizeof(AirFieldLockSingleton) == 0x4);
struct SessionMessageRoot {
    s32 slots;
};
static_assert(sizeof(SessionMessageRoot) == 0x4);
struct MotherShip {
    s32 table;
};
static_assert(sizeof(MotherShip) == 0x4);
struct BSP {
    s32 model;
};
static_assert(sizeof(BSP) == 0x4);
struct Battleship {
    u8 unknown_0[0x310];
    u32 field_310;
    u8 unknown_314[0x4C];
    s32 field_360;
};
static_assert(sizeof(Battleship) == 0x364);
#pragma pack(pop)
}
