#pragma once
#include "../auto/auto_support.h"

namespace game::habdd80 {
#pragma pack(push, 1)
struct GuiCurve;
struct Object_3;
struct Material;

struct GuiCurve {
    u8 unknown_0[0x104];
    String field_104;
    u8 unknown_10C[0x10];
    float field_11C;
    float field_120;
    float field_124;
    float field_128;
    Ref<Material> material_12C;
};
static_assert(sizeof(GuiCurve) == 0x130);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
#pragma pack(pop)
}
