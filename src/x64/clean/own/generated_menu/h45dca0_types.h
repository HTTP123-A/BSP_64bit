#pragma once
#include "../auto/auto_support.h"

namespace game::h45dca0 {
#pragma pack(push, 1)
struct EngineMovie;
struct MovieTrack;
struct Object_4;

struct EngineMovie {
    u8 unknown_0[0x68];
    Ref<Ref<MovieTrack>> field_68;
    s32 field_6C;
};
static_assert(sizeof(EngineMovie) == 0x70);
struct MovieTrack {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieTrack) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
