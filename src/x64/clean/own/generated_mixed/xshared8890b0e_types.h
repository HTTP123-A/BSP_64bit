// xshared8890b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared8890b0e {
#pragma pack(push, 1)
struct MemoryBacking;
struct Settings;
struct Game;
struct Object_4;
struct LuaMachine;
struct GameSettings;
struct Object_7;
struct LanguageEntryVector;
struct Object_9;
struct XenonSystemManager;
struct DownloadManager;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct FontRegistry;
struct SceneNode;
struct CloudManager;
struct Object_20;
struct Renderer;
struct GuiManager;
struct Object_23;
struct Object_24;
struct StorageOperation;
struct Receive28Range;
struct Receive28Vector;
struct Object_28;
struct Object_29;
struct PropertyRecord;
struct Atmosphere;
struct Scene;
struct Object_33;
struct Localization;
struct RenderService;
struct Object_36;

struct MemoryBacking {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(MemoryBacking) == 0x10);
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
    u8 unknown_9C[0x14];
    u8 isXboxCompatible;
    u8 unknown_B1[0x3];
};
static_assert(sizeof(Settings) == 0xB4);
struct Game {
    u8 unknown_0[0x634];
    u8 field_634;
    u8 unknown_635[0x13B3];
    Ref<Atmosphere> atmosphere_19E8;
    Ref<Scene> effects;
    Ref<Object_14> sea;
    u8 unknown_19F4[0x8];
    Ref<Object_13> camera;
    u8 unknown_1A00[0x8];
    Ref<Object_4> scriptHost;
};
static_assert(sizeof(Game) == 0x1A0C);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct GameSettings {
    u8 unknown_0[0x4];
    s32 width;
};
static_assert(sizeof(GameSettings) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct LanguageEntryVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(LanguageEntryVector) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_9) == 0x20);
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
struct Object_13 {
    u8 unknown_0[0x4C];
    float field_4C;
};
static_assert(sizeof(Object_13) == 0x50);
struct Object_14 {
    u8 unknown_0[0xA8];
    Ref<Object_15> field_A8;
};
static_assert(sizeof(Object_14) == 0xAC);
struct Object_15 {
    u8 unknown_0[0xF8];
    u8 field_F8;
    u8 unknown_F9[0x3];
};
static_assert(sizeof(Object_15) == 0xFC);
struct Object_16 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x3];
};
static_assert(sizeof(Object_16) == 0x18);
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
struct Object_20 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Renderer {
    u8 unknown_0[0x1A28];
    u32 field_1A28;
};
static_assert(sizeof(Renderer) == 0x1A2C);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_23 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct StorageOperation {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StorageOperation) == 0x4);
struct Receive28Range {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Receive28Range) == 0x4);
struct Receive28Vector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Receive28Vector) == 0x10);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct PropertyRecord {
    s32 field_0;
};
static_assert(sizeof(PropertyRecord) == 0x4);
struct Atmosphere {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Atmosphere) == 0x4);
struct Scene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Scene) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
struct RenderService {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderService) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
#pragma pack(pop)
}
