#pragma once
#include "../auto/auto_support.h"

namespace game::ha4cc10 {
#pragma pack(push, 1)
struct MovieDecoder;
struct Object_2;

struct MovieDecoder {
    u8 unknown_0[0x4];
    s32 movie;
    u8 unknown_8[0x14];
    float frameSeconds;
};
static_assert(sizeof(MovieDecoder) == 0x20);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
#pragma pack(pop)
}
