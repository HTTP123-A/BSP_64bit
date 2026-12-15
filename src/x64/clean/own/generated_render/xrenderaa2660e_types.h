// xrenderaa2660e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderaa2660e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct RenderMode;
struct Object_7;
struct RenderCommandQueue;
struct Object_9;
struct GUI;
struct Object_11;
struct Object_12;
struct Object_13;
struct GuiManager;
struct FoliageSystem;
struct Object_17;
struct Object_18;
struct ShadowOwner;
struct TerrainRenderBlock;
struct TerrainRenderObject;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct TextureAtlas;
struct Object_26;

struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x8];
    Ref<Object_5> field_8;
    u8 unknown_C[0x8];
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_4) == 0x24);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct RenderMode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderMode) == 0x4);
struct Object_7 {
    u8 unknown_0[0xEC];
    s32 field_EC;
    Ref<Object_9> field_F0;
};
static_assert(sizeof(Object_7) == 0xF4);
struct RenderCommandQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCommandQueue) == 0x4);
struct Object_9 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct GUI {
    u8 unknown_0[0xEC];
    u16 field_EC;
    u8 unknown_EE[0x6];
    s32 field_F4;
    u8 unknown_F8[0x9];
    u8 field_101;
    u8 unknown_102[0x2];
};
static_assert(sizeof(GUI) == 0x104);
struct Object_11 {
    Ref<Object_5> field_0;
    u8 unknown_4[0x8];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_11) == 0x2C);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    Ref<GuiManager> guiManager_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    s32 field_20;
    Ref<GuiManager> guiManager_24;
    s32 field_28;
};
static_assert(sizeof(Object_13) == 0x2C);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct FoliageSystem {
    u8 unknown_0[0xA0];
    s32 field_A0;
};
static_assert(sizeof(FoliageSystem) == 0xA4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct ShadowOwner {
    u8 unknown_0[0x54];
    Object_17 field_54;
    u8 unknown_60[0x4];
    Object_18 field_64;
};
static_assert(sizeof(ShadowOwner) == 0x70);
struct TerrainRenderBlock {
    s32 field_0;
};
static_assert(sizeof(TerrainRenderBlock) == 0x4);
struct TerrainRenderObject {
    s32 field_0;
    Ref<Object_21> field_4;
    Ref<Object_23> field_8;
    Ref<Object_24> field_C;
    Ref<Object_22> field_10;
};
static_assert(sizeof(TerrainRenderObject) == 0x14);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextureAtlas) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
#pragma pack(pop)
}
