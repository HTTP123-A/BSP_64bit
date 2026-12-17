#pragma once
#include "../auto/auto_support.h"

namespace game::render_renderer_draw_debug_sphere_records {
#pragma pack(push, 1)
struct RendererRecords24;
struct Renderer;
struct GeneratedModel;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_8;
struct Object_9;
struct Geometry;
struct Object_11;
struct RenderEntry;
struct Object_13;
struct Object_14;
struct Object_15;

struct RendererRecords24 {
    Ref<Object_5> field_0;
    s32 field_4;
};
static_assert(sizeof(RendererRecords24) == 0x8);
struct Renderer {
    u8 unknown_0[0x19E4];
    Ref<GeneratedModel> generatedModel_19E4;
    u8 unknown_19E8[0x324];
    RendererRecords24 field_1D0C;
    s32 field_1D14;
};
static_assert(sizeof(Renderer) == 0x1D18);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_5 {
    u8 items_0[1];
};
static_assert(sizeof(Object_5) == 0x1);
struct Object_7 {
    u8 unknown_0[0x198];
    s32 field_198;
};
static_assert(sizeof(Object_7) == 0x19C);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
struct Object_11 {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    u8 unknown_1C[0x4];
    Ref<Object_13> field_20;
};
static_assert(sizeof(Object_11) == 0x24);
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
struct Object_13 {
    u8 unknown_0[0x7C];
    Ref<Object_14> field_7C;
};
static_assert(sizeof(Object_13) == 0x80);
struct Object_14 {
    u8 unknown_0[0x9C];
    Ref<Object_15> field_9C;
};
static_assert(sizeof(Object_14) == 0xA0);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
#pragma pack(pop)
}
