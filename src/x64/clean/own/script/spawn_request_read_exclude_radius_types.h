#pragma once
#include "../auto/auto_support.h"

namespace game::script_spawn_request_read_exclude_radius {
#pragma pack(push, 1)
struct SpawnRequest {
    float ownHorizontal, enemyHorizontal, ownVertical, enemyVertical, formationHorizontal;
    float ownHorizontalSquared, enemyHorizontalSquared;
};
static_assert(sizeof(SpawnRequest) == 0x1C);
struct LuaObject { u32 words[5]; };
struct LuaReader { u32 words[5]; };
#pragma pack(pop)
}
