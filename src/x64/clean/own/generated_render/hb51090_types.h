#pragma once
#include "../auto/auto_support.h"

namespace game::hb51090 {
#pragma pack(push, 1)
struct Object_2;
struct LuminanceOwner;
struct ShadowTextureHolder;
struct RenderTextureSurfaceOwner;
struct RenderChild;
struct SizedStoragePool;
struct Material;
struct PostEffect20h;
struct Object_10;
struct Object_11;

struct Object_2 {
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_0;
    Ref<RenderTextureSurfaceOwner> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct LuminanceOwner {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0x1FC];
    Ref<RenderChild> renderChild_210;
    Ref<RenderChild> renderChild_214;
    Ref<RenderChild> renderChild_218;
    Ref<RenderChild> renderChild_21C;
    Ref<RenderChild> renderChild_220;
    Ref<RenderChild> renderChild_224;
    Object_2 field_228;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_230;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_234;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_238;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_23C;
    u32 field_240;
    Ref<Object_10> field_244;
    s32 field_248;
};
static_assert(sizeof(LuminanceOwner) == 0x24C);
struct ShadowTextureHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowTextureHolder) == 0x4);
struct RenderTextureSurfaceOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderTextureSurfaceOwner) == 0x4);
struct RenderChild {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderChild) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct PostEffect20h {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PostEffect20h) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
#pragma pack(pop)
}
