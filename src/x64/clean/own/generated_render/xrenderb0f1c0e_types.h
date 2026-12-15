// xrenderb0f1c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb0f1c0e {
#pragma pack(push, 1)
struct RenderBatchPreparationJob;
struct RenderResources;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct RenderChild;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct FrameTargets;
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
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Material;
struct Vector3f;
struct Object_45;
struct SceneRenderer;
struct Transform;
struct Object_47;
struct Object_48;
struct RenderCommand;
struct ShadowQueue;
struct Camera;
struct Object_52;
struct Object_53;
struct Object_54;
struct MaterialRecord;
struct Object_57;
struct Object_59;
struct Object_60;
struct Object_61;
struct Object_62;
struct Object_63;
struct RendererRecord;
struct Object_64;
struct RenderServiceTextureHelper;
struct Object_66;
struct Object_67;

struct RenderBatchPreparationJob {
    u8 unknown_0[0x4];
    s32 global00f8d444;
};
static_assert(sizeof(RenderBatchPreparationJob) == 0x8);
struct RenderResources {
    u8 unknown_0[0x10];
    Ref<Object_33> field_10;
    u8 unknown_14[0x4];
    Ref<Object_11> field_18;
    Ref<Object_24> field_1C;
    Ref<Object_12> field_20;
    Ref<Object_13> field_24;
    Ref<Object_14> field_28;
    Ref<Object_8> field_2C;
    Ref<Object_31> field_30;
    Ref<RenderServiceTextureHelper> renderServiceTextureHelper_34;
    Ref<Object_15> field_38;
    Ref<Object_16> field_3C;
    Ref<Object_17> field_40;
    Ref<Object_5> field_44;
    Ref<Object_6> field_48;
    Ref<Object_7> field_4C;
    Ref<Object_3> field_50;
    Ref<Object_38> field_54;
    Ref<Object_40> field_58;
    Ref<Object_39> field_5C;
    Ref<Object_25> field_60;
    Ref<Object_26> field_64;
    Ref<Object_28> field_68;
    Ref<Object_27> field_6C;
    Ref<Object_21> field_70;
    Ref<Object_22> field_74;
    Ref<Object_29> field_78;
    Ref<Object_30> field_7C;
    Ref<Object_23> field_80;
    u8 unknown_84[0x140];
    u8 field_1C4;
    u8 unknown_1C5[0x3];
    Ref<FrameTargets> frameTargets_1C8;
    Ref<Object_18> field_1CC;
    Ref<Object_4> field_1D0;
    Ref<Object_19> field_1D4;
    u8 unknown_1D8[0x478];
    Ref<RenderChild> renderChild_650;
    Ref<RenderChild> renderChild_654;
    Ref<RenderChild> renderChild_658;
    Ref<RenderChild> renderChild_65C;
    Ref<Object_32> field_660;
    Ref<Object_10> field_664;
    u8 unknown_668[0x4];
    Ref<Object_34> field_66C;
    Ref<Object_35> field_670;
    Ref<Object_36> field_674;
    Ref<Object_37> field_678;
};
static_assert(sizeof(RenderResources) == 0x67C);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct RenderChild {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderChild) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct FrameTargets {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrameTargets) == 0x4);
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
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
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
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_45 {
    u8 unknown_0[0x4];
    Ref<Object_54> field_4;
    Ref<Object_54> field_8;
};
static_assert(sizeof(Object_45) == 0xC);
struct SceneRenderer {
    u8 unknown_0[0x10];
    Ref<Transform> transform_10;
    u8 unknown_14[0x9C];
    u8 field_B0;
    u8 unknown_B1[0xEB];
    Vector3f field_19C;
    u8 unknown_1A8[0x8];
    float field_1B0;
    float field_1B4;
    float field_1B8;
    float field_1BC;
    Ref<Transform> transform_1C0;
    u8 unknown_1C4[0x10];
    s32 field_1D4;
    u8 unknown_1D8[0x41];
    u8 field_219;
    u8 unknown_21A[0x12];
    u8 field_22C;
    u8 field_22D;
    u8 unknown_22E[0xA];
    float field_238;
    u8 unknown_23C[0x8];
    float field_244;
    float field_248;
    float field_24C;
    u8 unknown_250[0x44C];
    Object_45 field_69C;
};
static_assert(sizeof(SceneRenderer) == 0x6A8);
struct Transform {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x3C];
    u8 field_44;
    u8 unknown_45[0x17];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Object_47 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_47) == 0x10);
struct Object_48 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_48) == 0x10);
struct RenderCommand {
    s32 key;
};
static_assert(sizeof(RenderCommand) == 0x4);
struct ShadowQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowQueue) == 0x4);
struct Camera {
    u8 unknown_0[0xA4];
    s32 root;
    u8 unknown_A8[0xE0];
    s32 field_188;
};
static_assert(sizeof(Camera) == 0x18C);
struct Object_52 {
    Ref<Object_45> field_0;
    Ref<Object_54> field_4;
};
static_assert(sizeof(Object_52) == 0x8);
struct Object_53 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_53) == 0x8);
struct Object_54 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_54) == 0xC);
struct MaterialRecord {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x34];
    u32 field_3C;
    u8 unknown_40[0x34];
    u32 field_74;
    u8 unknown_78[0x34];
    u32 field_AC;
    u8 unknown_B0[0x34];
    u32 field_E4;
    u8 unknown_E8[0x34];
    String field_11C;
    String field_124;
};
static_assert(sizeof(MaterialRecord) == 0x12C);
struct Object_57 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x34];
    u32 field_3C;
    u8 unknown_40[0x34];
    u32 field_74;
    u8 unknown_78[0x34];
    u32 field_AC;
    u8 unknown_B0[0x34];
    u32 field_E4;
    u8 unknown_E8[0x34];
    String field_11C;
    String field_124;
};
static_assert(sizeof(Object_57) == 0x12C);
struct Object_59 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_59) == 0x8);
struct Object_60 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_60) == 0x8);
struct Object_61 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_61) == 0x8);
struct Object_62 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_62) == 0x8);
struct Object_63 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_63) == 0x8);
struct RendererRecord {
    s32 field_0;
    Object_59 field_4;
    u8 unknown_C[0x30];
    Object_60 field_3C;
    u8 unknown_44[0x30];
    Object_61 field_74;
    u8 unknown_7C[0x30];
    Object_62 field_AC;
    u8 unknown_B4[0x30];
    Object_63 field_E4;
    u8 unknown_EC[0x30];
    String field_11C;
    String field_124;
    u32 field_12C;
};
static_assert(sizeof(RendererRecord) == 0x130);
struct Object_64 {
    s32 field_0;
    u8 unknown_4[0x118];
    String field_11C;
    String field_124;
};
static_assert(sizeof(Object_64) == 0x12C);
struct RenderServiceTextureHelper {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderServiceTextureHelper) == 0x4);
struct Object_66 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_66) == 0x4);
struct Object_67 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_67) == 0x4);
#pragma pack(pop)
}
