// xmenu68ab30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu68ab30e_types.h"

namespace game::xmenu68ab30e {
constexpr u32 kTable_EntityWarning = game::exe::vtable::Observer;   // table of functions
constexpr u32 kTable_HudBinocularsOverlayScreen = game::exe::var::rdata::rdata_CF79F8;   // table of functions
constexpr u32 kTable_HudBinocularsOverlayScreen_ = game::exe::var::rdata::rdata_CF79E0;   // table of functions
constexpr u32 kTable_HudBomberScreen = game::exe::vtable::WeaponGroupBomber;   // table of functions
constexpr u32 kTable_HudBomberScreen_ = game::exe::vtable::WeaponGroupBomberWatcher;   // table of functions
constexpr u32 kTable_HudScreenSlot24 = game::exe::var::rdata::rdata_CF7938;   // table of functions
constexpr u32 kTable_HudScreenSlot24_ = game::exe::var::rdata::rdata_CF7920;   // table of functions
constexpr u32 kTable_HudScreenSlot2F = game::exe::var::rdata::rdata_CF79B8;   // table of functions
constexpr u32 kTable_HudScreenSlot2F_ = game::exe::var::rdata::rdata_CF79A0;   // table of functions
constexpr u32 kTable_HudScreenSlot46 = game::exe::var::rdata::rdata_CF7978;   // table of functions
constexpr u32 kTable_HudScreenSlot46_ = game::exe::var::rdata::rdata_CF7960;   // table of functions
constexpr u32 kTable_InGameInterface = game::exe::vtable::InGameInterface;   // table of functions
constexpr u32 kText_Normal = game::exe::var::text::Normal;   // "Normal"
constexpr u32 kText__3DEffect = game::exe::var::text::n3DEffect;   // "3DEffect"
constexpr u32 kText_interface_Textures_game_ats = game::exe::var::text::interface_Textures_game_ats;   // "interface/Textures/game.ats"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_E188D8 = global<s32>(game::exe::var::playerObject);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
inline u8& g_E198CC = global<u8>(game::exe::var::data::data_E198CC);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(game::exe::var::mission::sounds);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
inline Ref<StorageOperation>& g_109CECC = global<Ref<StorageOperation>>(game::exe::var::mission::storage);
namespace exe {
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, game::exe::fn::mission::findSoundClass, self, {a1}); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, game::exe::fn::sound::BSP_SoundManager_FindTypeByName, self, {a1}); }
inline s32 SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A7E490, game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound, self, {a1, a2, a3, a4, a5}); }
inline s32 TextureAtlas_Unload(Word self, Word a1) { return callVia<s32>(k3_00AEFA30, game::exe::fn::scene::unloadAtlas, self, {a1}); }
inline s32 TextureAtlas_Load(Word self, Word a1) { return callVia<s32>(k3_00AF0060, game::exe::fn::scene::loadAtlas, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Game* StorageOperation_ResetAvailability(Word self) { return callVia<Game*>(k3_00BD3450, game::exe::fn::mission::storageCheckAgain, self); }
inline HudUnitPickScreen* operator_new(Word a1) { return call<HudUnitPickScreen*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 MenuPromptScreen_GetSingleton(Word self) { return callVia<s32>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline bool function_42A930(Word self, Word eax_) { return callWith<bool>(game::exe::fn::menu::fn_42A930, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline Object_78* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return callVia<Object_78*>(k3_004CE6F0, game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CE780, game::exe::fn::other::BSP_NativeAliasList_GrowCount, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D0990, game::exe::fn::render::BSP_RenderAliasList_EraseNode, self, {a1, a2, a3}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
template <class... A> s32 GameInputContexts_PushLevel(A... a) { return callVia<s32>(k3_004D8A50, game::exe::fn::camera::BSP_GameInputContexts_PushLevel_004d8a50, 0, {Word(a)...}); }
inline s32 function_4DCDB0(Word self, Word a1) { return callVia<s32>(k3_004DCDB0, game::exe::fn::menu::fn_4DCDB0, self, {a1}); }
inline s32 SoundSampleReference_Assign(Word self, Word a1) { return callVia<s32>(k3_004E7BB0, game::exe::fn::sound::BSP_SoundSampleReference_Assign, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
template <class... A> s32 FrontEndScreens_SetLevel1Set(A... a) { return callVia<s32>(k3_004F8530, game::exe::fn::other::BSP_FrontEndScreens_SetLevel1Set, 0, {Word(a)...}); }
inline InGameHudRootScreen* InGameScreen23_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005178B0, game::exe::fn::other::BSP_InGameScreen23_Construct, self); }
inline s32 HudBomberView_BindUnit(Word self, Word a1) { return callVia<s32>(k3_00519B00, game::exe::fn::weapons::BSP_HudBomberView_BindUnit, self, {a1}); }
inline InGameHudRootScreen* HudBinocularsScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_0051E950, game::exe::fn::hud::BSP_HudBinocularsScreen_Construct, self); }
inline s32 HudCommandBuildingView_BindUnitCamera(Word self, Word a1) { return callVia<s32>(k3_005213D0, game::exe::fn::camera::BSP_HudCommandBuildingView_BindUnitCamera, self, {a1}); }
inline s32 RefCountedPointerSlot_Destroy(Word self) { return callVia<s32>(k3_00524180, game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_00524180, self); }
inline InGameHudRootScreen* HudUnitPickScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_00525A90, game::exe::fn::hud::BSP_HudUnitPickScreen_Construct, self); }
inline InGameHudRootScreen* HudCountersScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_0052B030, game::exe::fn::hud::BSP_HudCountersScreen_Construct, self); }
inline s32 function_530630(Word self, Word a1) { return callVia<s32>(k3_00530630, game::exe::fn::menu::fn_530630, self, {a1}); }
template <class... A> InGameHudRootScreen* HudFormationScreen_Construct(Word self, A... a) { return callVia<InGameHudRootScreen*>(k3_00538E30, game::exe::fn::ai::BSP_HudFormationScreen_Construct, self, {Word(a)...}); }
inline InGameHudRootScreen* HudFreeCameraScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_00540BA0, game::exe::fn::camera::BSP_HudFreeCameraScreen_Construct, self); }
inline InGameHudRootScreen* HudScreen2E_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005472F0, game::exe::fn::hud::BSP_HudScreen2E_Construct, self); }
inline s32 VoiceSoundReference_Assign(Word self, Word a1) { return callVia<s32>(k3_0054D4C0, game::exe::fn::sound::BSP_VoiceSoundReference_Assign, self, {a1}); }
inline s32 SoundReference_Adopt(Word self, Word a1) { return callVia<s32>(k3_0054D510, game::exe::fn::sound::BSP_SoundReference_Adopt, self, {a1}); }
inline InGameHudRootScreen* HudHintsScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_0054D680, game::exe::fn::hud::BSP_HudHintsScreen_Construct, self); }
inline InGameHudRootScreen* HudIdleCameraScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_0054F8C0, game::exe::fn::camera::BSP_HudIdleCameraScreen_Construct, self); }
inline HudLimboScreen* HudLimboScreen_Construct(Word self) { return callVia<HudLimboScreen*>(k3_00565D40, game::exe::fn::hud::BSP_HudLimboScreen_Construct, self); }
inline s32 HudLimboScreen_SetState(Word self, Word a1) { return callVia<s32>(k3_00565FB0, game::exe::fn::planes::showLostScreen, self, {a1}); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, game::exe::fn::menu::fn_5AAAF0, self, {a1}); }
inline InGameHudRootScreen* InGameInterfaceScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005AAEF0, game::exe::fn::other::BSP_InGameInterfaceScreen_Construct_005aaef0, self); }
inline InGameHudRootScreen* Unknown_VtCF0ED8_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005BA7B0, game::exe::fn::other::Unknown_VtCF0ED8_Construct_005ba7b0, self); }
inline InGameHudRootScreen* HudMinimapScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005C0810, game::exe::fn::hud::BSP_HudMinimapScreen_Construct, self); }
inline InGameHudRootScreen* HudEngineMovieScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005CB0A0, game::exe::fn::planes::BSP_HudEngineMovieScreen_Construct, self); }
inline InGameHudRootScreen* HudMovieCameraScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005CC120, game::exe::fn::camera::BSP_HudMovieCameraScreen_Construct_005cc120, self); }
inline InGameHudRootScreen* HudMovieCameraDebugScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005CE610, game::exe::fn::camera::BSP_HudMovieCameraDebugScreen_Construct, self); }
inline InGameHudRootScreen* HudPauseMultiScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005D3540, game::exe::fn::hud::BSP_HudPauseMultiScreen_Construct, self); }
inline InGameHudRootScreen* HudObjectivesScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005EE440, game::exe::fn::script::BSP_HudObjectivesScreen_Construct, self); }
inline InGameHudRootScreen* HudOrderScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005F9440, game::exe::fn::hud::BSP_HudOrderScreen_Construct, self); }
inline Object_80* function_5FFB20(Word self, Word a1) { return callVia<Object_80*>(k3_005FFB20, game::exe::fn::menu::fn_5FFB20, self, {a1}); }
inline InGameHudRootScreen* HudPauseScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005FFCB0, game::exe::fn::hud::BSP_HudPauseScreen_Construct, self); }
inline InGameHudRootScreen* HudPauseCheatScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_00604780, game::exe::fn::hud::BSP_HudPauseCheatScreen_Construct, self); }
inline PlaneHudScreen* HudPlaneEffectsScreen_Construct(Word self) { return callVia<PlaneHudScreen*>(k3_00606470, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Construct, self); }
inline s32 PlaneHudScreen_BindPlane(Word self, Word a1) { return callVia<s32>(k3_00608D50, game::exe::fn::planes::BSP_PlaneHudScreen_BindPlane, self, {a1}); }
inline HudPlaneScreen* HudPlaneScreen_Construct(Word self) { return callVia<HudPlaneScreen*>(k3_00608E60, game::exe::fn::planes::BSP_HudPlaneScreen_Construct, self); }
inline s32 HudPlaneScreen_SetPlane(Word self, Word a1) { return callVia<s32>(k3_00609390, game::exe::fn::planes::BSP_HudPlaneScreen_SetPlane, self, {a1}); }
inline HudPlaneSpawnScreen* HudPlaneSpawnScreen_Construct(Word self) { return callVia<HudPlaneSpawnScreen*>(k3_0060CAE0, game::exe::fn::planes::BSP_HudPlaneSpawnScreen_Construct, self); }
inline s32 HudPlaneSpawnScreen_AttachPlane(Word self, Word a1) { return callVia<s32>(k3_0060CF90, game::exe::fn::planes::BSP_HudPlaneSpawnScreen_AttachPlane, self, {a1}); }
inline InGameHudRootScreen* HudScoringScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_0060FD90, game::exe::fn::hud::BSP_HudScoringScreen_Construct, self); }
inline InGameHudRootScreen* HudPowerupManagerScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_0061A480, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Construct, self); }
inline InGameHudRootScreen* HudSceneInitScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_00636D90, game::exe::fn::hud::BSP_HudSceneInitScreen_Construct, self); }
inline InGameHudRootScreen* HudMarkersScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_00640C80, game::exe::fn::hud::BSP_HudMarkersScreen_Construct, self); }
inline InGameHudRootScreen* HudSpectatorScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_00643DA0, game::exe::fn::hud::BSP_HudSpectatorScreen_Construct, self); }
inline s32 InGameInterface_StoreField1C(Word self, Word a1) { return callVia<s32>(k3_00644220, game::exe::fn::other::BSP_InGameInterface_StoreField1C, self, {a1}); }
inline s32 InGameHud_GetControlledUnit() { return callVia<s32>(k3_00644230, game::exe::fn::hud::BSP_InGameHud_GetControlledUnit, 0); }
inline s32 InGameHudRootScreen_SetInterface(Word self, Word a1, Word a2) { return callVia<s32>(k3_00646040, game::exe::fn::hud::BSP_InGameHudRootScreen_SetInterface, self, {a1, a2}); }
inline HudShipScreen45* Unknown_VtCF5E30_Construct(Word self) { return callVia<HudShipScreen45*>(k3_0064B780, game::exe::fn::other::Unknown_VtCF5E30_Construct_0064b780, self); }
inline s32 HudShipScreen45_SetUnit(Word self, Word a1) { return callVia<s32>(k3_0064D590, game::exe::fn::ships::BSP_HudShipScreen45_SetUnit, self, {a1}); }
inline s32 HudShipView_BindUnitCamera(Word self, Word a1) { return callVia<s32>(k3_0064DA40, game::exe::fn::ships::BSP_HudShipView_BindUnitCamera, self, {a1}); }
inline InGameHudRootScreen* HudSubmarineScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_00650140, game::exe::fn::ships::BSP_HudSubmarineScreen_Construct, self); }
inline HudUnitView* HudPeriscopeScreen_Construct(Word self) { return callVia<HudUnitView*>(k3_00650B00, game::exe::fn::ships::BSP_HudPeriscopeScreen_Construct, self); }
inline s32 HudUnitView_BindUnitAndReset(Word self, Word a1) { return callVia<s32>(k3_00651760, game::exe::fn::hud::BSP_HudUnitView_BindUnitAndReset, self, {a1}); }
inline InGameHudRootScreen* HudSupportManagerScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_006735D0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Construct, self); }
inline s32 HudBombView_EnsureCamera(Word self, Word a1, Word a2) { return callVia<s32>(k3_0067B4D0, game::exe::fn::weapons::BSP_HudBombView_EnsureCamera, self, {a1, a2}); }
inline InGameHudRootScreen* HudFollowScreen49_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_0067BE30, game::exe::fn::hud::BSP_HudFollowScreen49_Construct, self); }
inline s32 HudTorpedoBoatView_BindUnitCamera(Word self, Word a1) { return callVia<s32>(k3_0067C1A0, game::exe::fn::weapons::BSP_HudTorpedoBoatView_BindUnitCamera, self, {a1}); }
inline FrontEndScreen* PressStartScreen_Construct(Word self) { return callVia<FrontEndScreen*>(k3_0067C840, game::exe::fn::other::BSP_PressStartScreen_Construct, self); }
inline InGameHudRootScreen* Unknown_VtCF7184_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_006821C0, game::exe::fn::other::Unknown_VtCF7184_Construct_006821c0, self); }
inline s32 FrontEndManager_InitDefault() { return callVia<s32>(k3_00683A90, game::exe::fn::app::BSP_FrontEndManager_InitDefault, 0); }
inline bool FrontEndManager_ApplyInterfaceRequest(Word self, Word a1, Word a2) { return callVia<bool>(k3_00684600, game::exe::fn::other::BSP_FrontEndManager_ApplyInterfaceRequest, self, {a1, a2}); }
inline s32 FrontEndManager_DestroyBase(Word self) { return callVia<s32>(k3_00684FA0, game::exe::fn::menu::endManager, self); }
inline s32 function_686C20(Word self, Word a1) { return callVia<s32>(k3_00686C20, game::exe::fn::other::fn_686C20, self, {a1}); }
inline s32 InGameInterface_SetShipInputContexts() { return callVia<s32>(k3_00689FA0, game::exe::fn::ships::BSP_InGameInterface_SetShipInputContexts, 0); }
inline s32 InGameInterface_SetSubmarineInputContexts() { return callVia<s32>(k3_00689FC0, game::exe::fn::ships::BSP_InGameInterface_SetSubmarineInputContexts, 0); }
inline s32 InGameInterface_SetTorpedoBoatInputContexts() { return callVia<s32>(k3_00689FE0, game::exe::fn::weapons::BSP_InGameInterface_SetTorpedoBoatInputContexts, 0); }
inline InGameHudRootScreen* HudCommonOverlayScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_0068A8A0, game::exe::fn::hud::BSP_HudCommonOverlayScreen_Construct, self); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, game::exe::fn::hud::collapseOverlays, self, {a1, a2}); }
inline InGameHudRootScreen* InGameHudRootScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_0068BF60, game::exe::fn::hud::BSP_InGameHudRootScreen_Construct, self); }
inline bool AwardTracker_HasHintBeenShown(Word self, Word a1) { return callVia<bool>(k3_0068E600, game::exe::fn::awardTracker::hasHintBeenShown, self, {a1}); }
inline s32 AwardTracker_DropMissionSeenHint(Word self, Word a1) { return callVia<s32>(k3_0068EE00, game::exe::fn::script::BSP_AwardTracker_DropMissionSeenHint, self, {a1}); }
inline bool Plane_IsLocalInputEnabled(Word self) { return callVia<bool>(k3_007BB9A0, game::exe::fn::planes::BSP_Plane_IsLocalInputEnabled, self); }
inline bool AwardTracker_StoredHintListContains(Word self, Word a1) { return callVia<bool>(k3_007F8E00, game::exe::fn::other::BSP_AwardTracker_StoredHintListContains, self, {a1}); }
inline s32 function_7FAE60(Word self, Word a1) { return callVia<s32>(k3_007FAE60, game::exe::fn::menu::fn_7FAE60, self, {a1}); }
inline s32 SupportSite_BuildSupplyClassList(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0084D560, game::exe::fn::supportSite::buildSupplyClassList, self, {a1, a2, a3}); }
}
}
