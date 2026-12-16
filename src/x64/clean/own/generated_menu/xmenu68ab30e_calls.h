// xmenu68ab30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu68ab30e_types.h"

namespace game::xmenu68ab30e {
constexpr u32 kTable_EntityWarning = 0xCE3CD4;   // table of functions
constexpr u32 kTable_HudBinocularsOverlayScreen = 0xCF79F8;   // table of functions
constexpr u32 kTable_HudBinocularsOverlayScreen_ = 0xCF79E0;   // table of functions
constexpr u32 kTable_HudBomberScreen = 0xCEC590;   // table of functions
constexpr u32 kTable_HudBomberScreen_ = 0xCEC578;   // table of functions
constexpr u32 kTable_HudScreenSlot24 = 0xCF7938;   // table of functions
constexpr u32 kTable_HudScreenSlot24_ = 0xCF7920;   // table of functions
constexpr u32 kTable_HudScreenSlot2F = 0xCF79B8;   // table of functions
constexpr u32 kTable_HudScreenSlot2F_ = 0xCF79A0;   // table of functions
constexpr u32 kTable_HudScreenSlot46 = 0xCF7978;   // table of functions
constexpr u32 kTable_HudScreenSlot46_ = 0xCF7960;   // table of functions
constexpr u32 kTable_InGameInterface = 0xCF7A60;   // table of functions
constexpr u32 kText_Normal = 0xCECD20;   // "Normal"
constexpr u32 kText__3DEffect = 0xCE7860;   // "3DEffect"
constexpr u32 kText_interface_Textures_game_ats = 0xCF7A74;   // "interface/Textures/game.ats"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_E188D8 = global<s32>(0xE188D8);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
inline u8& g_E198CC = global<u8>(0xE198CC);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
inline Ref<StorageOperation>& g_109CECC = global<Ref<StorageOperation>>(0x109CECC);
namespace exe {
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, 0xA7ACF0, self, {a1}); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, 0xA7B0A0, self, {a1}); }
inline s32 SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA7E490, self, {a1, a2, a3, a4, a5}); }
inline s32 TextureAtlas_Unload(Word self, Word a1) { return call<s32>(0xAEFA30, self, {a1}); }
inline s32 TextureAtlas_Load(Word self, Word a1) { return call<s32>(0xAF0060, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Game* StorageOperation_ResetAvailability(Word self) { return callVia<Game*>(k3_00BD3450, 0xBD3450, self); }
inline HudUnitPickScreen* operator_new(Word a1) { return call<HudUnitPickScreen*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 MenuPromptScreen_GetSingleton(Word self) { return call<s32>(0x425D10, self); }
inline bool function_42A930(Word self, Word eax_) { return callWith<bool>(0x42A930, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline Object_78* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return call<Object_78*>(0x4CE6F0, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D0990, 0x4D0990, self, {a1, a2, a3}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, 0x4D7920, self, {a1}); }
template <class... A> s32 GameInputContexts_PushLevel(A... a) { return call<s32>(0x4D8A50, 0, {Word(a)...}); }
inline s32 function_4DCDB0(Word self, Word a1) { return callVia<s32>(k3_004DCDB0, 0x4DCDB0, self, {a1}); }
inline s32 SoundSampleReference_Assign(Word self, Word a1) { return call<s32>(0x4E7BB0, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
template <class... A> s32 FrontEndScreens_SetLevel1Set(A... a) { return call<s32>(0x4F8530, 0, {Word(a)...}); }
inline InGameHudRootScreen* InGameScreen23_Construct(Word self) { return call<InGameHudRootScreen*>(0x5178B0, self); }
inline s32 HudBomberView_BindUnit(Word self, Word a1) { return callVia<s32>(k3_00519B00, 0x519B00, self, {a1}); }
inline InGameHudRootScreen* HudBinocularsScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x51E950, self); }
inline s32 HudCommandBuildingView_BindUnitCamera(Word self, Word a1) { return call<s32>(0x5213D0, self, {a1}); }
inline s32 RefCountedPointerSlot_Destroy(Word self) { return call<s32>(0x524180, self); }
inline InGameHudRootScreen* HudUnitPickScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x525A90, self); }
inline InGameHudRootScreen* HudCountersScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x52B030, self); }
inline s32 function_530630(Word self, Word a1) { return callVia<s32>(k3_00530630, 0x530630, self, {a1}); }
template <class... A> InGameHudRootScreen* HudFormationScreen_Construct(Word self, A... a) { return call<InGameHudRootScreen*>(0x538E30, self, {Word(a)...}); }
inline InGameHudRootScreen* HudFreeCameraScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_00540BA0, 0x540BA0, self); }
inline InGameHudRootScreen* HudScreen2E_Construct(Word self) { return call<InGameHudRootScreen*>(0x5472F0, self); }
inline s32 VoiceSoundReference_Assign(Word self, Word a1) { return call<s32>(0x54D4C0, self, {a1}); }
inline s32 SoundReference_Adopt(Word self, Word a1) { return call<s32>(0x54D510, self, {a1}); }
inline InGameHudRootScreen* HudHintsScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x54D680, self); }
inline InGameHudRootScreen* HudIdleCameraScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x54F8C0, self); }
inline HudLimboScreen* HudLimboScreen_Construct(Word self) { return call<HudLimboScreen*>(0x565D40, self); }
inline s32 HudLimboScreen_SetState(Word self, Word a1) { return call<s32>(0x565FB0, self, {a1}); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, 0x5AAAF0, self, {a1}); }
inline InGameHudRootScreen* InGameInterfaceScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x5AAEF0, self); }
inline InGameHudRootScreen* Unknown_VtCF0ED8_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005BA7B0, 0x5BA7B0, self); }
inline InGameHudRootScreen* HudMinimapScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005C0810, 0x5C0810, self); }
inline InGameHudRootScreen* HudEngineMovieScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x5CB0A0, self); }
inline InGameHudRootScreen* HudMovieCameraScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x5CC120, self); }
inline InGameHudRootScreen* HudMovieCameraDebugScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_005CE610, 0x5CE610, self); }
inline InGameHudRootScreen* HudPauseMultiScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x5D3540, self); }
inline InGameHudRootScreen* HudObjectivesScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x5EE440, self); }
inline InGameHudRootScreen* HudOrderScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x5F9440, self); }
inline Object_80* function_5FFB20(Word self, Word a1) { return callVia<Object_80*>(k3_005FFB20, 0x5FFB20, self, {a1}); }
inline InGameHudRootScreen* HudPauseScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x5FFCB0, self); }
inline InGameHudRootScreen* HudPauseCheatScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x604780, self); }
inline PlaneHudScreen* HudPlaneEffectsScreen_Construct(Word self) { return callVia<PlaneHudScreen*>(k3_00606470, 0x606470, self); }
inline s32 PlaneHudScreen_BindPlane(Word self, Word a1) { return callVia<s32>(k3_00608D50, 0x608D50, self, {a1}); }
inline HudPlaneScreen* HudPlaneScreen_Construct(Word self) { return callVia<HudPlaneScreen*>(k3_00608E60, 0x608E60, self); }
inline s32 HudPlaneScreen_SetPlane(Word self, Word a1) { return callVia<s32>(k3_00609390, 0x609390, self, {a1}); }
inline HudPlaneSpawnScreen* HudPlaneSpawnScreen_Construct(Word self) { return callVia<HudPlaneSpawnScreen*>(k3_0060CAE0, 0x60CAE0, self); }
inline s32 HudPlaneSpawnScreen_AttachPlane(Word self, Word a1) { return call<s32>(0x60CF90, self, {a1}); }
inline InGameHudRootScreen* HudScoringScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x60FD90, self); }
inline InGameHudRootScreen* HudPowerupManagerScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x61A480, self); }
inline InGameHudRootScreen* HudSceneInitScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x636D90, self); }
inline InGameHudRootScreen* HudMarkersScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_00640C80, 0x640C80, self); }
inline InGameHudRootScreen* HudSpectatorScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x643DA0, self); }
inline s32 InGameInterface_StoreField1C(Word self, Word a1) { return callVia<s32>(k3_00644220, 0x644220, self, {a1}); }
inline s32 InGameHud_GetControlledUnit() { return call<s32>(0x644230, 0); }
inline s32 InGameHudRootScreen_SetInterface(Word self, Word a1, Word a2) { return call<s32>(0x646040, self, {a1, a2}); }
inline HudShipScreen45* Unknown_VtCF5E30_Construct(Word self) { return callVia<HudShipScreen45*>(k3_0064B780, 0x64B780, self); }
inline s32 HudShipScreen45_SetUnit(Word self, Word a1) { return call<s32>(0x64D590, self, {a1}); }
inline s32 HudShipView_BindUnitCamera(Word self, Word a1) { return call<s32>(0x64DA40, self, {a1}); }
inline InGameHudRootScreen* HudSubmarineScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_00650140, 0x650140, self); }
inline HudUnitView* HudPeriscopeScreen_Construct(Word self) { return call<HudUnitView*>(0x650B00, self); }
inline s32 HudUnitView_BindUnitAndReset(Word self, Word a1) { return callVia<s32>(k3_00651760, 0x651760, self, {a1}); }
inline InGameHudRootScreen* HudSupportManagerScreen_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_006735D0, 0x6735D0, self); }
inline s32 HudBombView_EnsureCamera(Word self, Word a1, Word a2) { return callVia<s32>(k3_0067B4D0, 0x67B4D0, self, {a1, a2}); }
inline InGameHudRootScreen* HudFollowScreen49_Construct(Word self) { return call<InGameHudRootScreen*>(0x67BE30, self); }
inline s32 HudTorpedoBoatView_BindUnitCamera(Word self, Word a1) { return callVia<s32>(k3_0067C1A0, 0x67C1A0, self, {a1}); }
inline FrontEndScreen* PressStartScreen_Construct(Word self) { return call<FrontEndScreen*>(0x67C840, self); }
inline InGameHudRootScreen* Unknown_VtCF7184_Construct(Word self) { return callVia<InGameHudRootScreen*>(k3_006821C0, 0x6821C0, self); }
inline s32 FrontEndManager_InitDefault() { return call<s32>(0x683A90, 0); }
inline bool FrontEndManager_ApplyInterfaceRequest(Word self, Word a1, Word a2) { return callVia<bool>(k3_00684600, 0x684600, self, {a1, a2}); }
inline s32 FrontEndManager_DestroyBase(Word self) { return call<s32>(0x684FA0, self); }
inline s32 function_686C20(Word self, Word a1) { return call<s32>(0x686C20, self, {a1}); }
inline s32 InGameInterface_SetShipInputContexts() { return callVia<s32>(k3_00689FA0, 0x689FA0, 0); }
inline s32 InGameInterface_SetSubmarineInputContexts() { return callVia<s32>(k3_00689FC0, 0x689FC0, 0); }
inline s32 InGameInterface_SetTorpedoBoatInputContexts() { return call<s32>(0x689FE0, 0); }
inline InGameHudRootScreen* HudCommonOverlayScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x68A8A0, self); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, 0x68AB80, self, {a1, a2}); }
inline InGameHudRootScreen* InGameHudRootScreen_Construct(Word self) { return call<InGameHudRootScreen*>(0x68BF60, self); }
inline bool AwardTracker_HasHintBeenShown(Word self, Word a1) { return call<bool>(0x68E600, self, {a1}); }
inline s32 AwardTracker_DropMissionSeenHint(Word self, Word a1) { return call<s32>(0x68EE00, self, {a1}); }
inline bool Plane_IsLocalInputEnabled(Word self) { return call<bool>(0x7BB9A0, self); }
inline bool AwardTracker_StoredHintListContains(Word self, Word a1) { return call<bool>(0x7F8E00, self, {a1}); }
inline s32 function_7FAE60(Word self, Word a1) { return callVia<s32>(k3_007FAE60, 0x7FAE60, self, {a1}); }
inline s32 SupportSite_BuildSupplyClassList(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x84D560, self, {a1, a2, a3}); }
}
}
