#pragma once
#include "../auto/auto_support.h"

namespace game::render_fun {
#pragma pack(push, 1)
struct Renderer;
struct Object_2;

struct Renderer {
    u8 unknown_0[0x45C];
    u8 items_45C[1];
    u8 unknown_45D[0x23];
    s32 items_480[1];
    u8 unknown_484[0x158C];
    Ref<Object_2> field_1A10;
    u8 unknown_1A14[0x194];
    s32 field_1BA8;
};
static_assert(sizeof(Renderer) == 0x1BAC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
#pragma pack(pop)
}
