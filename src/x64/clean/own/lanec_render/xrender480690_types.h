// xrender480690_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrender480690 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct TaggedLeaf;
struct RenderCommand;
struct SystemFogOwner;
struct Object_8;
struct BloomOwner;
struct Object_11;
struct MaterialRecord;
struct RenderRecord;
struct Object_14;
struct Object_15;
struct RendererRecord;
struct RenderStats;
struct Object_18;
struct SceneRenderer;
struct DiagnosticSink;
struct Object_20;
struct FrameTargets;
struct PostEffectPass;
struct Plane;
struct Object_24;
struct Object_25;
struct ScenePropertyBag;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;

struct Object_1 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xC];
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_3) == 0x24);
struct TaggedLeaf {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(TaggedLeaf) == 0x14);
struct RenderCommand {
    u8 unknown_0[0x14];
    String context;
};
static_assert(sizeof(RenderCommand) == 0x1C);
struct SystemFogOwner {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(SystemFogOwner) == 0x28);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct BloomOwner {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(BloomOwner) == 0x24);
struct Object_11 {
    s32 field_0;
};
static_assert(sizeof(Object_11) == 0x4);
struct MaterialRecord {
    u8 items_0[1];
    u8 unknown_1[0x3];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
    s32 field_A8;
    s32 field_AC;
    s32 field_B0;
    s32 field_B4;
    s32 field_B8;
    s32 field_BC;
    s32 field_C0;
    s32 field_C4;
    s32 field_C8;
    s32 field_CC;
    s32 field_D0;
    s32 field_D4;
    s32 field_D8;
    s32 field_DC;
    s32 field_E0;
    s32 field_E4;
    s32 field_E8;
    s32 field_EC;
    s32 field_F0;
    s32 field_F4;
    s32 field_F8;
    s32 field_FC;
    s32 field_100;
    s32 field_104;
    s32 field_108;
    s32 field_10C;
    s32 field_110;
    s32 field_114;
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    s32 field_128;
    s32 field_12C;
};
static_assert(sizeof(MaterialRecord) == 0x130);
struct RenderRecord {
    u8 unknown_0[0x124];
    s32 field_124;
    Object_11 field_128;
    MaterialRecord field_12C;
};
static_assert(sizeof(RenderRecord) == 0x25C);
struct Object_14 {
    Ref<MaterialRecord> materialRecord_0;
    u32 field_4;
    u8 unknown_8[0x30];
    s32 field_38;
};
static_assert(sizeof(Object_14) == 0x3C);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct RendererRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
    s32 field_A8;
    s32 field_AC;
    s32 field_B0;
    s32 field_B4;
    s32 field_B8;
    s32 field_BC;
    s32 field_C0;
    s32 field_C4;
    s32 field_C8;
    s32 field_CC;
    s32 field_D0;
    s32 field_D4;
    s32 field_D8;
    s32 field_DC;
    s32 field_E0;
    s32 field_E4;
    s32 field_E8;
    s32 field_EC;
    s32 field_F0;
    s32 field_F4;
    s32 field_F8;
    s32 field_FC;
    s32 field_100;
    s32 field_104;
    s32 field_108;
    s32 field_10C;
    s32 field_110;
    s32 field_114;
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    s32 field_128;
};
static_assert(sizeof(RendererRecord) == 0x12C);
struct RenderStats {
    u8 effect[4];
    Object_14 drawCalls;
    u8 unknown_40[0xDC];
    u32 name;
    u8 unknown_120[0x4];
    Object_15 sortKey;
    u8 unknown_128[0x4];
};
static_assert(sizeof(RenderStats) == 0x12C);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<RenderStats> renderStats_4;
    Ref<RenderStats> renderStats_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct SceneRenderer {
    u8 unknown_0[0x681];
    u8 field_681;
    u8 unknown_682[0xA];
    Object_18 field_68C;
    u8 unknown_698[0xC];
    s32 field_6A4;
};
static_assert(sizeof(SceneRenderer) == 0x6A8);
struct DiagnosticSink {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DiagnosticSink) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct FrameTargets {
    u8 unknown_0[0x3C];
    u8 field_3C;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(FrameTargets) == 0x40);
struct PostEffectPass {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(PostEffectPass) == 0x1C);
struct Plane {
    u8 unknown_0[0xC];
    float distance;
    u8 unknown_10[0x528];
    Ref<Object_29> field_538;
    u8 unknown_53C[0x1F0];
    Ref<Object_28> wheels;
};
static_assert(sizeof(Plane) == 0x730);
struct Object_24 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct ScenePropertyBag {
    Ref<Object_27> field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(ScenePropertyBag) == 0xC);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 items_8[1];
};
static_assert(sizeof(Object_27) == 0xC);
struct Object_28 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_28) == 0x3C);
struct Object_29 {
    u8 unknown_0[0x184];
    float field_184;
};
static_assert(sizeof(Object_29) == 0x188);
struct Object_30 {
    u8 unknown_0[0x22C];
    float field_22C;
    float field_230;
};
static_assert(sizeof(Object_30) == 0x234);
#pragma pack(pop)
}
