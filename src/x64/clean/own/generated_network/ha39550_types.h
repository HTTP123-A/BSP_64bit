#pragma once
#include "../auto/auto_support.h"

namespace game::ha39550 {
#pragma pack(push, 1)
struct BSP;

struct BSP {
    s32 model;
};
static_assert(sizeof(BSP) == 0x4);
#pragma pack(pop)
}
