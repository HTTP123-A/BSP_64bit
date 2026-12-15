#pragma once
#include "../auto/auto_support.h"

namespace game::hb48950 {
#pragma pack(push, 1)
struct HardwareVertexLayout;

struct HardwareVertexLayout {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HardwareVertexLayout) == 0x4);
#pragma pack(pop)
}
