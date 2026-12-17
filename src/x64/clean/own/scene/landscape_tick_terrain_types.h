#pragma once
#include "../auto/auto_support.h"

namespace game::scene_landscape_tick_terrain {
#pragma pack(push, 1)
struct Object_4 {
    u8 unknown_0[0x19FC];
    s32 field_19FC;
};
struct Landscape {
    u8 unknown_0[0x74];
    u32 field_74;
    u8 unknown_78[0x354];
    u32 field_3CC;
    u32 terrain;
    u32 coastMesh;
    u32 coastline;
    float time;
};
#pragma pack(pop)
}
