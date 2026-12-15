#pragma once
#include "../auto/auto_support.h"

namespace game::ha8fa30 {
#pragma pack(push, 1)
struct Viewport;
struct FrameTargets {
    u8 unknown_0[0x40];
};
struct ShadowTarget;
struct Matrix {
    float m[4][4];
};
struct Pair {
    u32 x, y;
};
struct DirectionalShadowOwner {
    s32 vtable;
    u8 unknown_4[0xC];
    Ref<Viewport> viewports[4];
    u8 unknown_20[0x224];
    Matrix viewportMatrices[4];
    u8 unknown_344[0x44];
    u32 width;
    u32 height;
    u8 unknown_390[0x160];
    Ref<FrameTargets> frameTargets[5];
};
#pragma pack(pop)
}
