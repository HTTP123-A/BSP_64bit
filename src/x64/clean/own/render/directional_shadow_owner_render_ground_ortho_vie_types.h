#pragma once
#include "../auto/auto_support.h"

namespace game::render_directional_shadow_owner_render_ground_ortho_vie {
#pragma pack(push, 1)
struct Object_6 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 field_D;
};
struct RenderCommandQueue;
struct Camera;
struct FoliageSystem;
struct Scene {
    u8 unknown_0[0x4];
    s32 references;
};
struct Matrix {
    float m[4][4];
};
struct CommandMetadata {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
struct DirectionalShadowOwner {
    u8 unknown_0[0x20];
    Ref<Camera> camera;
    u8 unknown_24[0xC];
    Ref<Scene> scene;
    s32 field_34;
    u8 unknown_38[0xC];
    Matrix field_44;
    u8 unknown_84[0xC0];
    Matrix groundMatrix;
    u8 unknown_184[0x328];
    float groundMatrixColumn[4];
    u8 unknown_4BC[0x44];
    s32 field_500;
    s32 viewport;
};
#pragma pack(pop)
}
