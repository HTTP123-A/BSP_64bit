// xrenderb4e140e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb4e140e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_7;
struct Object_8;
struct DistortionRecords;
struct DistortionOwner;
struct ShadowTextureHolder;
struct Object_12;
struct RenderChild;
struct SizedStoragePool;
struct Material;
struct Camera;
struct Viewport;
struct Object_18;
struct Object_20;
struct LuminanceOwner;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct TextureVector24;
struct Object_33;
struct TextureVector12;
struct Object_35;
struct RenderServiceTextureHelper;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Node;
struct Renderer;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x3C];
    Ref<Object_5> field_3C;
    u8 unknown_40[0x210];
    u8 field_250;
    u8 field_251;
    u8 unknown_252[0x2];
};
static_assert(sizeof(Object_4) == 0x254);
struct Object_5 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_7 {
    Ref<ShadowTextureHolder> shadowTextureHolder_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct DistortionRecords {
    s32 field_0;
};
static_assert(sizeof(DistortionRecords) == 0x4);
struct DistortionOwner {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_7 field_10;
    Ref<ShadowTextureHolder> shadowTextureHolder_18;
    Ref<RenderChild> renderChild_1C;
    Ref<RenderChild> renderChild_20;
    Object_8 field_24;
    Object_8 field_2C;
    Ref<Camera> camera_34;
    s32 field_38;
    s32 field_3C;
    Object_8 field_40;
    u8 unknown_48[0xF8];
    Object_8 field_140;
    u8 unknown_148[0xF8];
    Ref<RenderChild> renderChild_240;
    float field_244;
    float field_248;
    float field_24C;
    u8 field_250;
    u8 field_251;
    u8 unknown_252[0x2];
    DistortionRecords field_254;
    s32 field_258;
    s32 field_25C;
    u8 field_260;
    u8 unknown_261[0x3];
    s32 field_264;
    s32 field_268;
};
static_assert(sizeof(DistortionOwner) == 0x26C);
struct ShadowTextureHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowTextureHolder) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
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
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Viewport {
    u8 unknown_0[0x4];
    u32 users;
};
static_assert(sizeof(Viewport) == 0x8);
struct Object_18 {
    u8 unknown_0[0x24C];
    u8 field_24C;
    u8 unknown_24D[0x3];
};
static_assert(sizeof(Object_18) == 0x250);
struct Object_20 {
    Ref<Object_21> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct LuminanceOwner {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x200];
    Ref<Object_22> field_210;
    Ref<Object_25> field_214;
    Ref<Object_26> field_218;
    Ref<Object_27> field_21C;
    Ref<Object_28> field_220;
    Ref<Object_29> field_224;
    Object_20 field_228;
    s32 field_230;
    s32 field_234;
    Ref<Object_23> field_238;
    Ref<Object_24> field_23C;
    float field_240;
    Ref<Object_31> field_244;
    Ref<Object_30> field_248;
    u8 field_24C;
    u8 unknown_24D[0x3];
};
static_assert(sizeof(LuminanceOwner) == 0x250);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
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
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct TextureVector24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(TextureVector24) == 0xC);
struct Object_33 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_33) == 0x24);
struct TextureVector12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(TextureVector12) == 0xC);
struct Object_35 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct RenderServiceTextureHelper {
    u8 unknown_0[0x30];
    Ref<Object_37> field_30;
    u8 unknown_34[0x34];
    Ref<Object_38> field_68;
    u8 unknown_6C[0x1C];
    Ref<Object_39> field_88;
    u8 unknown_8C[0x24];
    Ref<Object_40> field_B0;
};
static_assert(sizeof(RenderServiceTextureHelper) == 0xB4);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Renderer) == 0x4);
#pragma pack(pop)
}
