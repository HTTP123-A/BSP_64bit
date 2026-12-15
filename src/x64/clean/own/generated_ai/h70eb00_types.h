#pragma once
#include "../auto/auto_support.h"

namespace game::h70eb00 {
#pragma pack(push, 1)
struct Object_2;
struct ObserverMember;
struct Geometry;
struct Object_4;
struct Unit;

struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct ObserverMember {
    u8 unknown_0[0x14];
    Ref<Unit> unit_14;
    Object_2 field_18;
    u8 unknown_1C[0x4DC];
    s32 field_4F8;
    u8 unknown_4FC[0x4];
    s32 field_500;
};
static_assert(sizeof(ObserverMember) == 0x504);
struct Geometry {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Geometry) == 0xC);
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
};
static_assert(sizeof(Object_4) == 0x24);
struct Unit {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    float field_100;
    float field_104;
};
static_assert(sizeof(Unit) == 0x108);
#pragma pack(pop)
}
