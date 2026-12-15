// xoceanba7530f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xoceanba7530f {
#pragma pack(push, 1)
struct Object_2;
struct OceanHeightGenerator;
struct Camera;
struct Viewport;
struct Object_6;
struct Object_7;
struct Object_8;
struct Geometry;
struct Material;
struct DrawSection;
struct GeneratedModel;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct FrameTargets;
struct Object_18;

struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct OceanHeightGenerator {
    u8 unknown_0[0x8];
    s32 field_8;
    Ref<Camera> camera_C;
    u8 unknown_10[0x4];
    s32 field_14;
    Ref<FrameTargets> writeIndex80;
    s32 currentIndex84;
    Ref<GeneratedModel> tapWeightsA0;
    Ref<Camera> camera_24;
    Ref<Material> material_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    Ref<Camera> camera_34;
    Ref<GeneratedModel> waveScale100;
    Ref<Material> material_3C;
    u8 unknown_40[0xC];
    s32 field_4C;
    Ref<GeneratedModel> generatedModel_50;
    Ref<Camera> camera_54;
    Ref<Material> material_58;
    u8 unknown_5C[0x24];
    s32 field_80;
    s32 field_84;
    s32 field_88;
    u8 unknown_8C[0x10];
    u32 field_9C;
    u8 unknown_A0[0x18];
    float field_B8;
    float field_BC;
    u8 items_C0[1];
    u8 unknown_C1[0xF];
    u8 items_D0[1];
    u8 unknown_D1[0xF];
    u8 items_E0[1];
    u8 unknown_E1[0xF];
    u8 items_F0[1];
    u8 unknown_F1[0xF];
    u32 field_100;
    u8 unknown_104[0x8];
    u32 field_10C;
};
static_assert(sizeof(OceanHeightGenerator) == 0x110);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Viewport {
    u8 unknown_0[0x4];
    u32 users;
};
static_assert(sizeof(Viewport) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
    float field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    float field_40;
    float field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    float field_58;
    float field_5C;
};
static_assert(sizeof(Object_8) == 0x60);
struct Geometry {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct DrawSection {
    u8 unknown_0[0x4];
    s32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
};
static_assert(sizeof(DrawSection) == 0x1C);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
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
};
static_assert(sizeof(Object_14) == 0xE0);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
    float field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    float field_40;
    float field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    float field_58;
    float field_5C;
};
static_assert(sizeof(Object_16) == 0x60);
struct FrameTargets {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrameTargets) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
