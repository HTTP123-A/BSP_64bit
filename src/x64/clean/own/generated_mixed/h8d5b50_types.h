#pragma once
#include "../auto/auto_support.h"

namespace game::h8d5b50 {
#pragma pack(push, 1)
struct Settings;
struct XenonSystemManager;
struct DownloadManager;
struct Game;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct FontRegistry;
struct SceneNode;
struct CloudManager;
struct Object_14;
struct Renderer;
struct GuiManager;
struct Atmosphere;
struct Scene;
struct Object_19;
struct Localization;
struct RenderService;
struct Object_22;

struct Settings {
    u8 unknown_0[0x4];
    s32 groups;
    u8 unknown_8[0x1];
    u8 hasSubtitles;
    u8 unknown_A[0xA];
    s32 fastSpecial;
    s32 field_18;
    u8 unknown_1C[0x2];
    u8 field_1E;
    u8 unknown_1F[0x21];
    u8 hasNoRumble;
    u8 swapsSticks;
    u8 invertsCamera;
    u8 invertsPlane;
    u8 swapsMapSticks;
    u8 unknown_45[0xF];
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x4];
    u8 field_60;
    u8 unknown_61[0x3];
    s32 gamma;
    s32 field_68;
    u8 field_6C;
    u8 unknown_6D[0x3];
    s32 field_70;
    u8 field_74;
    u8 unknown_75[0xF];
    u8 hasReflection;
    u8 unknown_85[0x1];
    u8 field_86;
    u8 unknown_87[0x5];
    u8 field_8C;
    u8 hasMotionBlur;
    u8 unknown_8E[0x2];
    s32 oldFilmEffect;
    u8 unknown_94[0x4];
    u32 downloadedContent;
};
static_assert(sizeof(Settings) == 0x9C);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct DownloadManager {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(DownloadManager) == 0x20);
struct Game {
    u8 unknown_0[0x634];
    u8 field_634;
    u8 unknown_635[0x13B3];
    Ref<Atmosphere> atmosphere_19E8;
    Ref<Scene> effects;
    Ref<Object_7> sea;
    u8 unknown_19F4[0x8];
    Ref<Object_6> camera;
};
static_assert(sizeof(Game) == 0x1A00);
struct Object_6 {
    u8 unknown_0[0x4C];
    float field_4C;
};
static_assert(sizeof(Object_6) == 0x50);
struct Object_7 {
    u8 unknown_0[0xA8];
    Ref<Object_8> field_A8;
};
static_assert(sizeof(Object_7) == 0xAC);
struct Object_8 {
    u8 unknown_0[0xF8];
    u8 field_F8;
    u8 unknown_F9[0x3];
};
static_assert(sizeof(Object_8) == 0xFC);
struct Object_9 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x3];
};
static_assert(sizeof(Object_9) == 0x18);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct FontRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FontRegistry) == 0x4);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
struct CloudManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudManager) == 0x4);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Renderer {
    u8 unknown_0[0x1A28];
    u32 field_1A28;
};
static_assert(sizeof(Renderer) == 0x1A2C);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Atmosphere {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Atmosphere) == 0x4);
struct Scene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Scene) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
struct RenderService {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderService) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
#pragma pack(pop)
}
