#pragma once
#include "../auto/auto_support.h"

namespace game::render_d3d9renderer_process_device_reset {
#pragma pack(push, 1)
struct D3D9Renderer;
struct Platform;
struct Object_3;

struct D3D9Renderer {
    u8 unknown_0[0x196C];
    s32 field_196C;
    u8 unknown_1970[0xA0];
    Ref<Object_3> field_1A10;
    u8 unknown_1A14[0x14];
    u32 field_1A28;
    u8 unknown_1A2C[0xC];
    s32 field_1A38;
    u8 unknown_1A3C[0x8];
    s32 field_1A44;
    u8 unknown_1A48[0x342];
    u8 field_1D8A;
    u8 unknown_1D8B[0x5];
    s32 field_1D90;
};
static_assert(sizeof(D3D9Renderer) == 0x1D94);
struct Platform {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0xD];
    u8 field_41;
    u8 unknown_42[0x2];
};
static_assert(sizeof(Platform) == 0x44);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
#pragma pack(pop)
}
