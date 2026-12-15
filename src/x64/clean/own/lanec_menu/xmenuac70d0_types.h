// xmenuac70d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuac70d0 {
#pragma pack(push, 1)
struct GuiGroupPool;
struct GuiProgbar;
struct Object_4;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Bad_alloc_std;
struct GuiFrameBox;
struct GeneratedModel;
struct Geometry;
struct GuiTimedEntryBase;
struct TerrainRenderObject;
struct TerrainHeightField;
struct TerrainGridU32;

struct GuiGroupPool {
    s32 allocatorList;
};
static_assert(sizeof(GuiGroupPool) == 0x4);
struct GuiProgbar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiProgbar) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Object_4 field_4;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_5 {
    Ref<Object_6> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x8];
    u32 field_14;
};
static_assert(sizeof(Object_7) == 0x18);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct GuiFrameBox {
    u8 unknown_0[0x4C];
    Ref<GeneratedModel> sceneNode;
    u8 unknown_50[0x9C];
    u16 stateIndex;
    u8 unknown_EE[0x2];
};
static_assert(sizeof(GuiFrameBox) == 0xF0);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
struct GuiTimedEntryBase {
    s32 field_0;
};
static_assert(sizeof(GuiTimedEntryBase) == 0x4);
struct TerrainRenderObject {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
};
static_assert(sizeof(TerrainRenderObject) == 0x14);
struct TerrainHeightField {
    u8 unknown_0[0x2C];
    s32 field_2C;
};
static_assert(sizeof(TerrainHeightField) == 0x30);
struct TerrainGridU32 {
    s32 field_0;
    s32 field_4;
    Ref<s32> field_8;
};
static_assert(sizeof(TerrainGridU32) == 0xC);
#pragma pack(pop)
}
