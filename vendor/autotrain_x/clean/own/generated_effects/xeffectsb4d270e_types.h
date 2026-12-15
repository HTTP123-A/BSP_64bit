// xeffectsb4d270e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsb4d270e {
#pragma pack(push, 1)
struct PostEffectCapture;
struct Object_2;
struct Object_3;
struct Object_5;
struct Object_4;
struct Object_7;
struct Object_6;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct PostEffect;
struct Object_14;
struct MeshObject;
struct Camera;
struct Viewport;
struct Object_18;
struct Object_19;
struct Geometry;
struct Object_21;
struct Object_22;
struct Object_23;
struct PostEffect20Owner;
struct Object_25;
struct Node;
struct Object_27;
struct PostEffectOwner;
struct Object_29;
struct Object_30;
struct Object_31;
struct PostEffect20h;
struct Material;
struct FrameTargets;
struct Object_35;
struct Object_36;
struct Object_37;
struct DrawSection;
struct GeneratedModel;
struct SizedStoragePool;
struct PostEffectDrawRecord;
struct PostEffect24h;
struct Object_43;
struct Object_44;
struct PostEffectPass;
struct Object_46;
struct PostEffectState;
struct D3D9Surface;
struct Object_49;

struct PostEffectCapture {
    u8 unknown_0[0x8];
    Ref<Object_3> field_8;
    Ref<D3D9Surface> d3D9Surface_C;
    u8 unknown_10[0x4];
    u8 field_14;
    u8 unknown_15[0x3];
};
static_assert(sizeof(PostEffectCapture) == 0x18);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Object_5 field_18;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
};
static_assert(sizeof(Object_4) == 0xF0);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    Object_7 field_1C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
};
static_assert(sizeof(Object_6) == 0xF0);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    float field_0;
    float field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_10) == 0x28);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct PostEffect {
    u8 unknown_0[0x8];
    Ref<FrameTargets> frameTargets_8;
    Ref<Camera> camera_C;
    Ref<GeneratedModel> generatedModel_10;
    Ref<Object_22> field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(PostEffect) == 0x20);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct MeshObject {
    u8 unknown_0[0x4];
    u32 references;
};
static_assert(sizeof(MeshObject) == 0x8);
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
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_21 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
};
static_assert(sizeof(Object_21) == 0x70);
struct Object_22 {
    u8 unknown_0[0x7C];
    Ref<Object_23> field_7C;
};
static_assert(sizeof(Object_22) == 0x80);
struct Object_23 {
    u8 unknown_0[0x9C];
    Ref<Object_49> field_9C;
};
static_assert(sizeof(Object_23) == 0xA0);
struct PostEffect20Owner {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_27> field_8;
    Ref<Node> node_C;
    Ref<Node> node_10;
    Ref<Object_25> field_14;
    s32 field_18;
};
static_assert(sizeof(PostEffect20Owner) == 0x1C);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct PostEffectOwner {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_31> field_8;
    Ref<Node> node_C;
    Ref<Node> node_10;
    Ref<Object_30> field_14;
    Ref<Object_29> field_18;
    s32 field_1C;
};
static_assert(sizeof(PostEffectOwner) == 0x20);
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
struct PostEffect20h {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<Camera> camera_C;
    Ref<GeneratedModel> generatedModel_10;
    Ref<Material> material_14;
    Ref<PostEffectDrawRecord> postEffectDrawRecord_18;
    Ref<FrameTargets> frameTargets_1C;
};
static_assert(sizeof(PostEffect20h) == 0x20);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct FrameTargets {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrameTargets) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct DrawSection {
    u8 unknown_0[0x4];
    u32 references;
    s32 primitiveType;
    s32 threshold;
    Ref<FrameTargets> adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
};
static_assert(sizeof(DrawSection) == 0x1C);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct PostEffectDrawRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PostEffectDrawRecord) == 0x4);
struct PostEffect24h {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<Camera> camera_C;
    Ref<GeneratedModel> generatedModel_10;
    Ref<Material> material_14;
    Ref<Object_37> field_18;
    Ref<PostEffectDrawRecord> postEffectDrawRecord_1C;
    s32 field_20;
};
static_assert(sizeof(PostEffect24h) == 0x24);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
struct Object_44 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct PostEffectPass {
    u8 unknown_0[0x24];
    float field_24;
    float field_28;
};
static_assert(sizeof(PostEffectPass) == 0x2C);
struct Object_46 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_46) == 0x8);
struct PostEffectState {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 unknown_18[0x8];
    float field_20;
    u8 unknown_24[0x10];
    u8 field_34;
    u8 unknown_35[0x3];
    float field_38;
    s32 field_3C;
    u8 unknown_40[0x28];
    Ref<PostEffect24h> postEffect24h_68;
    float field_6C;
    u8 unknown_70[0x8];
    s32 field_78;
    u8 unknown_7C[0x24];
    float field_A0;
    u8 unknown_A4[0x10];
    u8 field_B4;
    u8 unknown_B5[0x3];
    float field_B8;
    u8 field_BC;
    u8 unknown_BD[0x3];
    float field_C0;
    float field_C4;
    float field_C8;
};
static_assert(sizeof(PostEffectState) == 0xCC);
struct D3D9Surface {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Surface) == 0x4);
struct Object_49 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_49) == 0x4);
#pragma pack(pop)
}
