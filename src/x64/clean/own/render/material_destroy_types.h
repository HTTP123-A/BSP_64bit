#pragma once
#include "../auto/auto_support.h"

namespace game::render_material_destroy {
#pragma pack(push, 1)
struct Object_2;
struct Material;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_7;

struct Object_2 {
    Ref<Object_4> field_0;
    u32 field_4;
    u8 unknown_8[0x1C];
    u16 field_24;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_2) == 0x28);
struct Material {
    s32 vtable;
    u8 unknown_4[0x8];
    Ref<Object_5> actualPhysicalTypeIds0109dc30;
    u8 firstTexture[38];
    u8 unknown_36[0x46];
    Ref<Object_3> shader;
    Ref<String> parameters;
    u8 unknown_84[0x7C];
    s32 parameterCount;
    u8 unknown_104[0x9];
    u8 field_10D;
    u8 unknown_10E[0x2];
};
static_assert(sizeof(Material) == 0x110);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4400];
    u16 items_4400[1];
    u8 unknown_4402[0xFE];
    u16 field_4500;
    u8 unknown_4502[0x2];
};
static_assert(sizeof(Object_7) == 0x4504);
#pragma pack(pop)
}
