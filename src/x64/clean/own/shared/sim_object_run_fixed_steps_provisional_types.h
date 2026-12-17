#pragma once
#include "../auto/auto_support.h"

namespace game::shared_sim_object_run_fixed_steps_provisional {
#pragma pack(push, 1)
struct SimObject;

struct SimObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SimObject) == 0x4);
#pragma pack(pop)
}
