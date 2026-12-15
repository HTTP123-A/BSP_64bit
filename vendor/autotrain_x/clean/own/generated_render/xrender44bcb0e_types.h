// xrender44bcb0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrender44bcb0e {
#pragma pack(push, 1)
struct CloudEntity;
struct LightingConfiguration;
struct RenderAliasIterator;
struct Object_5;
struct Lighting;
struct Light;
struct Object_9;
struct Object_10;
struct Object_8;
struct Game;
struct RenderCommandQueue;
struct Scene;
struct Object_14;
struct SceneResource;
struct AmbientLight;
struct DirectionalLight;
struct Screenshot;
struct Profiler;
struct Object_20;
struct Object_21;
struct ShadowMap;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct FrontEndPreview;
struct GuiManager;
struct NetworkPacketStatistics;
struct Object_31;
struct Object_32;
struct Object_33;
struct Library;
struct Object_35;
struct Object_36;
struct RenderAliasList;
struct Object_38;
struct Object_39;
struct Object_40;
struct InterfaceView;
struct Object_42;
struct Object_43;
struct RenderService;

struct CloudEntity {
    u8 unknown_0[0x1A8];
    u8 field_1A8;
    u8 unknown_1A9[0x3];
};
static_assert(sizeof(CloudEntity) == 0x1AC);
struct LightingConfiguration {
    s32 ambientF48;
    s32 ambientMode3F58;
    s32 ambientCubeF68;
    s32 baseDiffuseFc8;
    s32 diffuseMode3Fd8;
    s32 baseSpecularFe8;
    s32 diffuseScaleFfc;
    s32 specularScale1000;
    u8 unknown_20[0x60];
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
    u8 unknown_B0[0x4];
    float field_B4;
    u8 unknown_B8[0x4];
    float field_BC;
    float field_C0;
};
static_assert(sizeof(LightingConfiguration) == 0xC4);
struct RenderAliasIterator {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
};
static_assert(sizeof(RenderAliasIterator) == 0x8);
struct Object_5 {
    Ref<Object_5> field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct Lighting {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Lighting) == 0x10);
struct Light {
    u8 unknown_0[0x1B4];
    s32 field_1B4;
    s32 field_1B8;
    s32 field_1BC;
    s32 field_1C0;
    s32 field_1C4;
    s32 field_1C8;
    s32 field_1CC;
    s32 field_1D0;
    u8 unknown_1D4[0xC];
    float field_1E0;
    float field_1E4;
    float field_1E8;
};
static_assert(sizeof(Light) == 0x1EC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    float field_0;
    float field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_8 {
    u8 unknown_0[0xF48];
    float field_F48;
    float field_F4C;
    float field_F50;
    float field_F54;
    Object_9 field_F58;
    u8 unknown_F68[0x8];
    Object_10 field_F70;
    u8 unknown_F84[0x44];
    u32 field_FC8;
    u8 unknown_FCC[0xC];
    s32 field_FD8;
    s32 field_FDC;
    s32 field_FE0;
    s32 field_FE4;
    s32 field_FE8;
    s32 field_FEC;
    s32 field_FF0;
    s32 field_FF4;
    u8 unknown_FF8[0x4];
    s32 field_FFC;
    s32 field_1000;
    s32 field_1004;
    s32 field_1008;
};
static_assert(sizeof(Object_8) == 0x100C);
struct Game {
    u8 unknown_0[0x34];
    s32 field_34;
    u8 unknown_38[0x59C];
    s32 state;
    u8 unknown_5D8[0x1418];
    Ref<Object_32> sea;
    u8 unknown_19F4[0x4];
    Ref<Light> light_19F8;
    s32 camera;
    u8 unknown_1A00[0x5E4];
    s32 sessionMode;
    u8 unknown_1FE8[0x70];
    u8 field_2058;
    u8 unknown_2059[0x138];
    u8 field_2191;
    u8 unknown_2192[0x5E];
    s32 frameSeconds;
    u8 unknown_21F4[0x4F90];
    u8 field_7184;
    u8 unknown_7185[0x3];
};
static_assert(sizeof(Game) == 0x7188);
struct RenderCommandQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCommandQueue) == 0x4);
struct Scene {
    u8 unknown_0[0x5FC];
    Ref<Object_8> field_5FC;
    u8 unknown_600[0x13EC];
    Ref<Scene> scene_19EC;
    u8 unknown_19F0[0x4];
    Ref<Lighting> lighting_19F4;
    Ref<Light> light_19F8;
};
static_assert(sizeof(Scene) == 0x19FC);
struct Object_14 {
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
};
static_assert(sizeof(Object_14) == 0x40);
struct SceneResource {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(SceneResource) == 0x8);
struct AmbientLight {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AmbientLight) == 0x4);
struct DirectionalLight {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DirectionalLight) == 0x4);
struct Screenshot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Screenshot) == 0x4);
struct Profiler {
    u8 unknown_0[0x24];
    Ref<s32> field_24;
};
static_assert(sizeof(Profiler) == 0x28);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x54];
    Ref<InterfaceView> interfaceView_54;
    u8 unknown_58[0x4];
    Ref<InterfaceView> interfaceView_5C;
};
static_assert(sizeof(Object_21) == 0x60);
struct ShadowMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowMap) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x1C];
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_26) == 0x2C);
struct Object_27 {
    u8 unknown_0[0x70];
    Ref<FrontEndPreview> frontEndPreview_70;
};
static_assert(sizeof(Object_27) == 0x74);
struct FrontEndPreview {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(FrontEndPreview) == 0x8);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct NetworkPacketStatistics {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkPacketStatistics) == 0x4);
struct Object_31 {
    u8 unknown_0[0x1C];
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_31) == 0x2C);
struct Object_32 {
    u8 unknown_0[0xA8];
    Ref<Object_42> field_A8;
};
static_assert(sizeof(Object_32) == 0xAC);
struct Object_33 {
    s32 field_0;
    s32 field_4;
    String field_8;
};
static_assert(sizeof(Object_33) == 0x10);
struct Library {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Library) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<Object_36> field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_36>> field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct RenderAliasList {
    u8 unknown_0[0x4];
    Ref<Object_39> field_4;
    s32 field_8;
};
static_assert(sizeof(RenderAliasList) == 0xC);
struct Object_38 {
    s32 field_0;
    Ref<Object_40> field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    Ref<Object_40> field_0;
    Ref<Ref<Object_40>> field_4;
    String field_8;
};
static_assert(sizeof(Object_39) == 0x10);
struct Object_40 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_40>> field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct InterfaceView {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InterfaceView) == 0x4);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
struct RenderService {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderService) == 0x4);
#pragma pack(pop)
}
