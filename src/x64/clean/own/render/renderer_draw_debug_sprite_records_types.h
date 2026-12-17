#pragma once
#include "../auto/auto_support.h"

namespace game::render_renderer_draw_debug_sprite_records {
#pragma pack(push, 1)
struct RendererRecords40;
struct Renderer;
struct GeneratedModel;
struct Camera;
struct Object_6;
struct Object_7;
struct Geometry;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct RenderEntry;
struct Object_14;
struct Object_15;
struct Object_16;

struct RendererRecords40 {
    Ref<Object_10> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords40) == 0xC);
struct Renderer {
    u8 unknown_0[0x19E8];
    Ref<GeneratedModel> generatedModel_19E8;
    u8 unknown_19EC[0x32C];
    RendererRecords40 field_1D18;
};
static_assert(sizeof(Renderer) == 0x1D24);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 items_0[1];
};
static_assert(sizeof(Object_10) == 0x1);
struct Object_11 {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    u8 unknown_0[0x10];
    Ref<Camera> camera_10;
    u8 unknown_14[0x4];
    s32 field_18;
    u8 unknown_1C[0x4];
    Ref<Object_14> field_20;
};
static_assert(sizeof(Object_12) == 0x24);
struct RenderEntry {
    u8 unknown_0[40];
};
static_assert(sizeof(RenderEntry) == 40);
struct FrameObjects {
    u8 unknown_0[0x4];
    struct {
        Ref<RenderEntry> items;
        s32 count;
    } renderEntries;
};
static_assert(sizeof(FrameObjects) == 0xC);
struct Object_14 {
    u8 unknown_0[0x7C];
    Ref<Object_15> field_7C;
};
static_assert(sizeof(Object_14) == 0x80);
struct Object_15 {
    u8 unknown_0[0x9C];
    Ref<Object_16> field_9C;
};
static_assert(sizeof(Object_15) == 0xA0);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
#pragma pack(pop)
}
