#pragma once
#include "../auto/auto_support.h"

namespace game::hb05420 {
#pragma pack(push, 1)
struct ParticleRow {
    u16 particle;
    u16 unknown_2;
    float depth;
};
#pragma pack(pop)
}
