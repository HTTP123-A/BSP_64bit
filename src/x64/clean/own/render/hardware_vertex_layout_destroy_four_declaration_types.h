#pragma once
#include "../auto/auto_support.h"

namespace game::render_hardware_vertex_layout_destroy_four_declaration {
#pragma pack(push, 1)
struct HardwareVertexLayout;

struct HardwareVertexLayout {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HardwareVertexLayout) == 0x4);
#pragma pack(pop)
}
