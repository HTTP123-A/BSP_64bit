#pragma once
#include "../auto/auto_support.h"

namespace game::ships_unit_clear_inferior_failure_property {
#pragma pack(push, 1)
struct DummyTargetVehicle;
struct Object_2;
struct SessionMessage;

struct DummyTargetVehicle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DummyTargetVehicle) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    float entries;
};
static_assert(sizeof(SessionMessage) == 0x24);
#pragma pack(pop)
}
