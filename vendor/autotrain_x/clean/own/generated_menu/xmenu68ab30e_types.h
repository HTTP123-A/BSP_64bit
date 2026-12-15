// xmenu68ab30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu68ab30e {
#pragma pack(push, 1)
struct SoundSampleReference;
struct SoundReference;
struct InGameInterface;
struct Plane;
struct RefCountedPointerSlot;
struct PooledStringList;
struct RenderAliasList;
struct Object_11;
struct AwardTracker;
struct Game;
struct Object_12;
struct HudBombView;
struct Object_14;
struct Object_15;
struct SoundManager;
struct Object_17;
struct FrontEndScreen;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_27;
struct Object_26;
struct Object_28;
struct Object_30;
struct Object_29;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct InGameHudRootScreen;
struct HudCommonOverlayScreen;
struct HudMarkersScreen;
struct HudBinocularsScreen;
struct HudScreen2E;
struct InGameInterfaceScreen;
struct HudMinimapScreen;
struct HudFormationScreen;
struct HudObjectivesScreen;
struct HudOrderScreen;
struct HudPlaneScreen;
struct HudPlaneEffectsScreen;
struct PlaneHudScreen;
struct HudPlaneSpawnScreen;
struct Unknown;
struct HudShipScreen45;
struct HudPeriscopeScreen;
struct HudUnitView;
struct HudSubmarineScreen;
struct HudFreeCameraScreen;
struct HudIdleCameraScreen;
struct HudMovieCameraDebugScreen;
struct HudMovieCameraScreen;
struct HudEngineMovieScreen;
struct HudHintsScreen;
struct InGameScreen23;
struct HudFollowScreen49;
struct HudUnitPickScreen;
struct HudSceneInitScreen;
struct HudPauseScreen;
struct HudPauseCheatScreen;
struct HudScoringScreen;
struct HudPauseMultiScreen;
struct HudLimboScreen;
struct HudSpectatorScreen;
struct HudSupportManagerScreen;
struct HudPowerupManagerScreen;
struct HudCountersScreen;
struct TitleScreen;
struct PressStartScreen;
struct Object_75;
struct Object_76;
struct Object_77;
struct Object_78;
struct SizedStoragePool;
struct Object_80;
struct Object_81;
struct HudBomberView;
struct HudShipView;
struct HudTorpedoBoatView;
struct HudCommandBuildingView;
struct Object_86;
struct SupportSite;
struct TextureAtlas;
struct StorageOperation;

struct SoundSampleReference {
    Ref<Object_15> field_0;
};
static_assert(sizeof(SoundSampleReference) == 0x4);
struct SoundReference {
    Ref<Object_12> field_0;
};
static_assert(sizeof(SoundReference) == 0x4);
struct InGameInterface {
    u32 table;
    s32 field_4;
    u8 unknown_8[0x14];
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x14];
    s32 field_38;
    u8 unknown_3C[0x4];
    Ref<InGameHudRootScreen> screenConstructed;
    Ref<InGameHudRootScreen> inGameHudRootScreen_44;
    Ref<InGameHudRootScreen> inGameHudRootScreen_48;
    Ref<InGameHudRootScreen> inGameHudRootScreen_4C;
    Ref<InGameHudRootScreen> inGameHudRootScreen_50;
    Ref<InGameHudRootScreen> inGameHudRootScreen_54;
    Ref<InGameHudRootScreen> inGameHudRootScreen_58;
    Ref<InGameHudRootScreen> inGameHudRootScreen_5C;
    Ref<InGameHudRootScreen> inGameHudRootScreen_60;
    Ref<InGameHudRootScreen> inGameHudRootScreen_64;
    Ref<HudPlaneScreen> hudPlaneScreen_68;
    Ref<PlaneHudScreen> planeHudScreen_6C;
    Ref<HudBomberView> ambientSoundSource;
    Ref<HudPlaneSpawnScreen> ambientSoundInstance;
    Ref<HudShipScreen45> hudShipScreen45_78;
    Ref<HudShipView> hudShipView_7C;
    Ref<HudTorpedoBoatView> hudTorpedoBoatView_80;
    Ref<HudUnitView> hudUnitView_84;
    Ref<InGameHudRootScreen> inGameHudRootScreen_88;
    Ref<HudBombView> hudBombView_8C;
    Ref<InGameHudRootScreen> inGameHudRootScreen_90;
    Ref<InGameHudRootScreen> inGameHudRootScreen_94;
    Ref<InGameHudRootScreen> inGameHudRootScreen_98;
    Ref<InGameHudRootScreen> inGameHudRootScreen_9C;
    Ref<InGameHudRootScreen> inGameHudRootScreen_A0;
    Ref<InGameHudRootScreen> inGameHudRootScreen_A4;
    Ref<InGameHudRootScreen> inGameHudRootScreen_A8;
    Ref<InGameHudRootScreen> inGameHudRootScreen_AC;
    Ref<HudCommandBuildingView> hudCommandBuildingView_B0;
    Ref<InGameHudRootScreen> inGameHudRootScreen_B4;
    Ref<InGameHudRootScreen> inGameHudRootScreen_B8;
    Ref<InGameHudRootScreen> inGameHudRootScreen_BC;
    Ref<InGameHudRootScreen> inGameHudRootScreen_C0;
    Ref<InGameHudRootScreen> inGameHudRootScreen_C4;
    Ref<InGameHudRootScreen> inGameHudRootScreen_C8;
    Ref<InGameHudRootScreen> inGameHudRootScreen_CC;
    u8 unknown_D0[0x4];
    Ref<InGameHudRootScreen> inGameHudRootScreen_D4;
    Ref<InGameHudRootScreen> inGameHudRootScreen_D8;
    Ref<InGameHudRootScreen> inGameHudRootScreen_DC;
    Ref<InGameHudRootScreen> inGameHudRootScreen_E0;
    Ref<InGameHudRootScreen> inGameHudRootScreen_E4;
    Ref<HudLimboScreen> hudLimboScreen_E8;
    u8 unknown_EC[0x14];
    SoundSampleReference field_100;
    SoundReference field_104;
};
static_assert(sizeof(InGameInterface) == 0x108);
struct Plane {
    u8 unknown_0[0x5D];
    u8 dead;
    u8 unknown_5E[0x12];
    s32 cause;
    u8 unknown_74[0x35C];
    s32 carrier;
    u8 unknown_3D4[0x164];
    Ref<Object_14> field_538;
};
static_assert(sizeof(Plane) == 0x53C);
struct RefCountedPointerSlot {
    Ref<Plane> plane_0;
};
static_assert(sizeof(RefCountedPointerSlot) == 0x4);
struct PooledStringList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PooledStringList) == 0x4);
struct RenderAliasList {
    u8 unknown_0[0x4];
    Ref<Object_77> field_4;
};
static_assert(sizeof(RenderAliasList) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_81> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct AwardTracker {
    u8 unknown_0[0x18];
    s32 lastClass;
    u8 unknown_1C[0x14];
    u32 field_30;
    u8 unknown_34[0x14];
    PooledStringList field_48;
    u8 unknown_4C[0x8];
    RenderAliasList field_54;
    u8 unknown_5C[0x10];
    Ref<s32> field_6C;
    s32 field_70;
    u32 field_74;
    s32 field_78;
    Object_11 field_7C;
};
static_assert(sizeof(AwardTracker) == 0x88);
struct Game {
    u8 unknown_0[0x5E8];
    s32 field_5E8;
    u8 field_5EC;
    u8 unknown_5ED[0x63];
    AwardTracker profile;
    u8 unknown_6D8[0x11F4];
    Ref<Object_86> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
    u8 unknown_18F0[0xDC];
    Ref<Object_20> world;
    u8 unknown_19D0[0x504];
    s32 field_1ED4;
    u8 unknown_1ED8[0x10C];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct HudBombView {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(HudBombView) == 0x38);
struct Object_14 {
    u8 unknown_0[0x10C];
    Ref<Object_15> field_10C;
};
static_assert(sizeof(Object_14) == 0x110);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct SoundManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundManager) == 0x4);
struct Object_17 {
    Ref<FrontEndScreen> frontEndScreen_0;
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct FrontEndScreen {
    u32 table;
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
    s32 page;
    s32 buffers;
    s32 samples;
    s32 sampleQuality;
    u8 swap;
    u8 unknown_19[0x3];
    s32 fullScreenMovies;
    s32 isWindowed;
    float shrinkWideScreenMovie;
    float moviePlayMovie;
    u8 unknown_2C[0x4];
    u8 refresh;
    u8 unknown_31[0x3];
    float interval;
    u8 unknown_38[0x8];
    float field_40;
    float field_44;
    u8 field_48;
    u8 unknown_49[0x3];
    s32 field_4C;
    s32 field_50;
    float field_54;
};
static_assert(sizeof(FrontEndScreen) == 0x58);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    s32 field_8;
    u32 field_C;
    Ref<Object_23> field_10;
    s32 field_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    u8 unknown_0[0x88];
    Ref<Object_28> field_88;
    u8 unknown_8C[0xE0];
    Ref<Object_21> field_16C;
    u8 unknown_170[0x1E8];
    Ref<Object_25> field_358;
    u8 unknown_35C[0x8];
    Ref<Object_31> field_364;
    u8 unknown_368[0x50];
    Ref<Object_33> field_3B8;
};
static_assert(sizeof(Object_20) == 0x3BC);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    Ref<Object_24> field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    Ref<Object_22> field_0;
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    Ref<SupportSite> supportSite_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x784];
    u32 field_784;
    u8 unknown_788[0x4];
    s32 field_78C;
};
static_assert(sizeof(Object_24) == 0x790);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    Ref<Object_26> field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_26 {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x6D4];
    Object_27 field_72C;
};
static_assert(sizeof(Object_26) == 0x730);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<Object_28> field_4;
    Ref<Object_29> field_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_29 {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x1130];
    Object_30 field_1188;
};
static_assert(sizeof(Object_29) == 0x118C);
struct Object_31 {
    u8 unknown_0[0x4];
    Ref<Object_31> field_4;
    Ref<Object_32> field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x71C];
    s32 field_774;
    s32 field_778;
};
static_assert(sizeof(Object_32) == 0x77C);
struct Object_33 {
    u8 unknown_0[0x4];
    Ref<Object_33> field_4;
    Ref<Object_34> field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x2CC];
    s32 field_324;
    u8 unknown_328[0x8];
    s32 field_330;
    u8 unknown_334[0x10];
    s32 field_344;
};
static_assert(sizeof(Object_34) == 0x348);
struct InGameHudRootScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameHudRootScreen) == 0x4);
struct HudCommonOverlayScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCommonOverlayScreen) == 0x4);
struct HudMarkersScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMarkersScreen) == 0x4);
struct HudBinocularsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudBinocularsScreen) == 0x4);
struct HudScreen2E {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudScreen2E) == 0x4);
struct InGameInterfaceScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameInterfaceScreen) == 0x4);
struct HudMinimapScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMinimapScreen) == 0x4);
struct HudFormationScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudFormationScreen) == 0x4);
struct HudObjectivesScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudObjectivesScreen) == 0x4);
struct HudOrderScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudOrderScreen) == 0x4);
struct HudPlaneScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPlaneScreen) == 0x4);
struct HudPlaneEffectsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPlaneEffectsScreen) == 0x4);
struct PlaneHudScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneHudScreen) == 0x4);
struct HudPlaneSpawnScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPlaneSpawnScreen) == 0x4);
struct Unknown {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unknown) == 0x4);
struct HudShipScreen45 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudShipScreen45) == 0x4);
struct HudPeriscopeScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPeriscopeScreen) == 0x4);
struct HudUnitView {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudUnitView) == 0x4);
struct HudSubmarineScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudSubmarineScreen) == 0x4);
struct HudFreeCameraScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudFreeCameraScreen) == 0x4);
struct HudIdleCameraScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudIdleCameraScreen) == 0x4);
struct HudMovieCameraDebugScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMovieCameraDebugScreen) == 0x4);
struct HudMovieCameraScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMovieCameraScreen) == 0x4);
struct HudEngineMovieScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudEngineMovieScreen) == 0x4);
struct HudHintsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudHintsScreen) == 0x4);
struct InGameScreen23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameScreen23) == 0x4);
struct HudFollowScreen49 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudFollowScreen49) == 0x4);
struct HudUnitPickScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudUnitPickScreen) == 0x4);
struct HudSceneInitScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudSceneInitScreen) == 0x4);
struct HudPauseScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPauseScreen) == 0x4);
struct HudPauseCheatScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPauseCheatScreen) == 0x4);
struct HudScoringScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudScoringScreen) == 0x4);
struct HudPauseMultiScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPauseMultiScreen) == 0x4);
struct HudLimboScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudLimboScreen) == 0x4);
struct HudSpectatorScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudSpectatorScreen) == 0x4);
struct HudSupportManagerScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudSupportManagerScreen) == 0x4);
struct HudPowerupManagerScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPowerupManagerScreen) == 0x4);
struct HudCountersScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCountersScreen) == 0x4);
struct TitleScreen {
    u8 unknown_0[0x40];
    Ref<FrontEndScreen> frontEndScreen_40;
};
static_assert(sizeof(TitleScreen) == 0x44);
struct PressStartScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PressStartScreen) == 0x4);
struct Object_75 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    u32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_75) == 0x10);
struct Object_76 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_76) == 0x8);
struct Object_77 {
    Ref<Object_77> field_0;
    Ref<Object_78> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_77) == 0x10);
struct Object_78 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_78>> field_4;
};
static_assert(sizeof(Object_78) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_80 {
    u8 unknown_0[0x114];
    u8 field_114;
    u8 unknown_115[0x3];
};
static_assert(sizeof(Object_80) == 0x118);
struct Object_81 {
    Ref<Object_81> field_0;
    Ref<Object_81> field_4;
    Ref<Object_81> field_8;
};
static_assert(sizeof(Object_81) == 0xC);
struct HudBomberView {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudBomberView) == 0x4);
struct HudShipView {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudShipView) == 0x4);
struct HudTorpedoBoatView {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudTorpedoBoatView) == 0x4);
struct HudCommandBuildingView {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCommandBuildingView) == 0x4);
struct Object_86 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_86) == 0x2C);
struct SupportSite {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SupportSite) == 0x4);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextureAtlas) == 0x4);
struct StorageOperation {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StorageOperation) == 0x4);
#pragma pack(pop)
}
