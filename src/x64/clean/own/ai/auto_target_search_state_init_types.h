#pragma once
#include "../auto/auto_support.h"

namespace game::ai_auto_target_search_state_init {
#pragma pack(push, 1)
struct AutoTarget;

struct AutoTarget {
    u8 unknown_0[0x4];
    s32 thinkCountdown;
    s32 retainedScore;
    s32 issueMoveFlag;
    float field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(AutoTarget) == 0x1C);
#pragma pack(pop)
}
