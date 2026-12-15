// xships759330e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships759330e {
#pragma pack(push, 1)
struct MotherShip;
struct AirOpsStockSnapshot;
struct SessionMessage;
struct Object_4;
struct UnitMessage;
struct Object_6;
struct Object_8;
struct UnitTickableEntity;
struct LuaObject;
struct Object_10;
struct AttributionRef;
struct Object_12;
struct Observer;
struct List;
struct Object_15;

struct MotherShip {
    u8 unknown_0[0x538];
    Ref<Object_4> field_538;
};
static_assert(sizeof(MotherShip) == 0x53C);
struct AirOpsStockSnapshot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOpsStockSnapshot) == 0x4);
struct SessionMessage {
    u8 unknown_0[0x12C];
    AirOpsStockSnapshot field_12C;
};
static_assert(sizeof(SessionMessage) == 0x130);
struct Object_4 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_4) == 0x74);
struct UnitMessage {
    s32 table;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u16 unitId;
    u8 isFromGuest;
    u8 unknown_1B[0x1];
};
static_assert(sizeof(UnitMessage) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_6) == 0x18F0);
struct Object_8 {
    s32 field_0;
    u8 unknown_4[0x4];
    u8 field_8;
    u8 unknown_9[0x2B];
    u32 field_34;
};
static_assert(sizeof(Object_8) == 0x38);
struct UnitTickableEntity {
    u8 unknown_0[0x1F0];
    Object_8 field_1F0;
};
static_assert(sizeof(UnitTickableEntity) == 0x228);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct AttributionRef {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
    u16 field_18;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(AttributionRef) == 0x1C);
struct Object_12 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
    u16 field_18;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_12) == 0x1C);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct List {
    u8 unknown_0[0x4];
    Ref<Object_15> end;
    s32 count;
};
static_assert(sizeof(List) == 0xC);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
    u8 unknown_8[0xC];
    s32 field_14;
};
static_assert(sizeof(Object_15) == 0x18);
#pragma pack(pop)
}
