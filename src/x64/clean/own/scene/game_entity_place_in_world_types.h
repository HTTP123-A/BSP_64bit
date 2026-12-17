#pragma once
#include "../auto/auto_support.h"

namespace game::scene_game_entity_place_in_world {
#pragma pack(push, 1)
struct Landscape;
struct Object_2;
struct Object_3;

struct Landscape {
    u8 unknown_0[0x30];
    s32 field_30;
};
static_assert(sizeof(Landscape) == 0x34);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
#pragma pack(pop)
}
