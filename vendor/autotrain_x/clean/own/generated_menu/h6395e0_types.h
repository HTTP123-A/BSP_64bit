#pragma once
#include "../auto/auto_support.h"

namespace game::h6395e0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Vector3f;
struct Object_3;
struct Object_5;
struct Transform;
struct HudMarker;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector3f) == 0x10);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Vector3f field_18;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    u32 field_78;
};
static_assert(sizeof(Object_3) == 0x7C);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
struct HudMarker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMarker) == 0x4);
#pragma pack(pop)
}
