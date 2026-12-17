#pragma once
#include "../auto/auto_support.h"

namespace game::effects_particle_rows_sort_descending {
#pragma pack(push, 1)
struct ParticleRow {
    u16 particle;
    u16 unknown_2;
    float depth;
};
#pragma pack(pop)
}
