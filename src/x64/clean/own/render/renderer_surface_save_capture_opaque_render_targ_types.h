#pragma once
#include "../auto/auto_support.h"

namespace game::render_renderer_surface_save_capture_opaque_render_targ {
#pragma pack(push, 1)
struct RendererSurfaceSave;
struct D3D9Renderer;
struct Object_3;
struct Object_4;
struct Object_5;

struct RendererSurfaceSave {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RendererSurfaceSave) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x1A10];
    s32 field_1A10;
    u8 unknown_1A14[0x310];
    Ref<Object_4> field_1D24;
    u8 unknown_1D28[0x4];
    RendererSurfaceSave field_1D2C;
};
static_assert(sizeof(D3D9Renderer) == 0x1D30);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<u32> field_4;
    u32 field_8;
    u8 unknown_C[0x14];
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_3) == 0x28);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x2C];
    s32 field_2C;
};
static_assert(sizeof(Object_5) == 0x30);
#pragma pack(pop)
}
