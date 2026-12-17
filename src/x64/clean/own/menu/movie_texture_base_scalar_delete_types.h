#pragma once
#include "../auto/auto_support.h"

namespace game::menu_movie_texture_base_scalar_delete {
#pragma pack(push, 1)
struct MovieTextureBase;
struct MovieDecoder;
struct Object_2;
struct Object_4;
struct Object_5;

struct MovieTextureBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieTextureBase) == 0x4);
struct MovieDecoder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieDecoder) == 0x4);
struct Object_2 {
    Ref<Object_4> field_0;
    u8 unknown_4[0x8];
    u8 items_C[1];
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_2) == 0x10);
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
#pragma pack(pop)
}
