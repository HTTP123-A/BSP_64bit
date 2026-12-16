// xmission4d7d50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission4d7d50e_types.h"

namespace game::xmission4d7d50e {
constexpr u32 kFunction_4C6880 = 0x4C6880;
constexpr u32 kFunction_696590 = 0x696590;
constexpr u32 kFunction_Game_InputDeadlineCallback = 0x6965A0;
constexpr u32 kFunction_GuiInput_ReadPointerActivation = 0x696430;
constexpr u32 kFunction_GuiListbox_ReadDefaultInput = 0x696470;
constexpr u32 kFunction_GuiSound_RequestSelectionFlags = 0x941250;
constexpr u32 kFunction_PromptResult_LeaveSession = 0x4D7B50;
constexpr u32 kFunction_PromptResult_LeaveSession_ = 0x4D7B10;
constexpr u32 kTable_GameRecord = 0xCE7AAC;   // table of functions
constexpr u32 kText_ButtonLamp_Icon = 0xCEDD58;   // "ButtonLamp_Icon"
constexpr u32 kText_ButtonText_Text = 0xCEDD48;   // "ButtonText_Text"
constexpr u32 kText_Effects_Flares_Textures = 0xCE820C;   // "Effects\Flares\Textures\"
constexpr u32 kText_Effects_Numbers = 0xCE81E4;   // "Effects\Numbers\"
constexpr u32 kText_Effects_Traceline = 0xCE81F8;   // "Effects\Traceline\"
constexpr u32 kText_FE_multi_terminated = 0xCE79F4;   // "FE.multi_terminated"
constexpr u32 kText_FE_multi_terminated_client = 0xCE7A28;   // "FE.multi_terminated_client"
constexpr u32 kText_GGame_MultiInterfaceUpdate_SCENE_AUTO_TE = 0xCE79C0;   // "GGame::MultiInterfaceUpdate() -> SCENE_AUTO_TERM"
constexpr u32 kText_GGame_MultiInterfaceUpdate_SCENE_TERM = 0xCE7A44;   // "GGame::MultiInterfaceUpdate() -> SCENE_TERM"
constexpr u32 kText_GGame_OnDestroy = 0xCE7C98;   // "GGame::OnDestroy()"
constexpr u32 kText_GGame_OnInit = 0xCE823C;   // "GGame::OnInit"
constexpr u32 kText_GGame_OnInitOnce = 0xCE7CDC;   // "GGame::OnInitOnce"
constexpr u32 kText_Particles_Textures = 0xCE8228;   // "Particles\Textures\"
constexpr u32 kText_Scripts_global_luaMW_init_lua = 0xCE7CBC;   // "Scripts\global\luaMW_init.lua"
constexpr u32 kText_ingame_multi_gameclosed = 0xCE79A8;   // "ingame.multi_gameclosed"
constexpr u32 kText_ingame_multi_gameclosed_xbox = 0xCE7A08;   // "ingame.multi_gameclosed_xbox"
constexpr u32 kText_interface__Common_lua = 0xCE81AC;   // "interface/_Common.lua"
constexpr u32 kText_interface_textures_common_ats = 0xCE81C4;   // "interface/textures/common.ats"
inline Ref<Object_22>& g_E18678 = global<Ref<Object_22>>(0xE18678);
inline Ref<Object_23>& g_E1867C = global<Ref<Object_23>>(0xE1867C);
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(0xE188A8);
inline Ref<Object_33>& g_E18DB0 = global<Ref<Object_33>>(0xE18DB0);
inline Ref<Object_34>& g_E1930C = global<Ref<Object_34>>(0xE1930C);
inline Ref<Object_15>& g_E19698 = global<Ref<Object_15>>(0xE19698);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<Object_30>& g_E198BC = global<Ref<Object_30>>(0xE198BC);
inline Ref<Object_6>& g_E198C4 = global<Ref<Object_6>>(0xE198C4);
inline s32& g_E19900 = global<s32>(0xE19900);
inline Ref<MenuPromptScreen>& g_F1B038 = global<Ref<MenuPromptScreen>>(0xF1B038);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline u8& g_F88A30 = global<u8>(0xF88A30);
inline u8& g_F88A31 = global<u8>(0xF88A31);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_39>& g_F89A54 = global<Ref<Object_39>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_38>& g_F89AA8 = global<Ref<Object_38>>(0xF89AA8);
inline Ref<Object_10>& g_F8A2FC = global<Ref<Object_10>>(0xF8A2FC);
inline Ref<Object_14>& g_F8ABE8 = global<Ref<Object_14>>(0xF8ABE8);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(0xF8BBF4);
inline s32& g_F8BBFC = global<s32>(0xF8BBFC);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
namespace exe {
inline bool OnlineSystem_Create() { return callVia<bool>(k3_00992A50, 0x992A50, 0); }
inline bool OnlineSystem_Destroy() { return callVia<bool>(k3_00992AC0, 0x992AC0, 0); }
inline s32 InputBackend_ConfigureClass(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A917E0, 0xA917E0, self, {a1, a2, a3}); }
inline s32 function_A9AC60(Word self) { return callVia<s32>(k3_00A9AC60, 0xA9AC60, self); }
inline s32 function_A9AC80(Word self) { return callVia<s32>(k3_00A9AC80, 0xA9AC80, self); }
inline s32 GuiManager_SetSafeZoneVisible(Word self, Word a1) { return call<s32>(0xAA2110, self, {a1}); }
inline s32 Gui_SetPointerActivationReader(Word self) { return call<s32>(0xAA6BE0, self); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiButton_SetSelectionCallback(Word self) { return call<s32>(0xAAB5E0, self); }
inline s32 TextureAtlas_LoadDirectory(Word a1) { return call<s32>(0xAEFF40, 0, {a1}); }
inline s32 TextureAtlas_Load(Word self, Word a1) { return call<s32>(0xAF0060, self, {a1}); }
inline s32 LuaStateOwner_ConstructBorrowedWithDoFile(Word self, Word a1) { return callVia<s32>(k3_00B65E20, 0xB65E20, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B65E80, 0xB65E80, self); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaGlobals_ResetUnlessLoaded_Provisional(Word self) { return call<s32>(0xB6D3C0, self); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, 0xBDCB30, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, 0xBE0A30, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 GameSettings_GetSingleton(Word self) { return call<s32>(0x424C40, self); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 GameTuning_GetSingleton(Word self) { return call<s32>(0x42E740, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 SceneDatabase_CreateSingleton() { return callVia<s32>(k3_0046F350, 0x46F350, 0); }
inline s32 SceneDatabase_DestroySingleton() { return callVia<s32>(k3_0046F3E0, 0x46F3E0, 0); }
inline s32 SoldierGlobals_GetSingleton(Word self) { return call<s32>(0x485520, self); }
inline s32 GameClassRegistry_ClearGlobals() { return callVia<s32>(k3_004A9AC0, 0x4A9AC0, 0); }
inline s32 PlanePartClasses_LoadGlobals() { return call<s32>(0x4A9BD0, 0); }
inline s32 ShipExplosion_LoadGlobals() { return callVia<s32>(k3_004AF290, 0x4AF290, 0); }
inline bool Session_IsClientStage3Or4(Word self) { return callVia<bool>(k3_004B61C0, 0x4B61C0, self); }
inline s32 MultiplayerInterface_ApplyPendingSize(Word self) { return call<s32>(0x4BDF50, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline Object_27* FrontEndFrame_GetOrCreate(Word self) { return callVia<Object_27*>(k3_004C1AC0, 0x4C1AC0, self); }
inline GuiSoundSet* SoundRequestQueue_GetSingleton(Word self) { return call<GuiSoundSet*>(0x4C1B90, self); }
inline s32 GameSingleton_00f8aafc_GetOrCreate(Word self) { return call<s32>(0x4C1C50, self); }
inline s32 GameSingleton_00e19a64_GetOrCreate(Word self) { return call<s32>(0x4C1D10, self); }
inline s32 Game_UpdatePlayerSlotUnitFlags(Word self) { return callVia<s32>(k3_004C3A80, 0x4C3A80, self); }
inline s32 Game_OnInitTitle(Word self) { return call<s32>(0x4C9A70, self); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, 0x4CD0F0, self, {a1, a2, a3}); }
inline s32 Game_CreateEnumRegistryAndUniverseLibrary() { return callVia<s32>(k3_004D3040, 0x4D3040, 0); }
inline s32 Game_EnqueueStateRequest(Word self, Word a1) { return call<s32>(0x4D3ED0, self, {a1}); }
inline s32 GameSingleton_00f8a71c_GetOrCreate(Word self) { return call<s32>(0x4D6CE0, self); }
inline s32 Game_ShowSessionLostMessage(Word self, Word a1) { return callVia<s32>(k3_004D7BA0, 0x4D7BA0, self, {a1}); }
inline s32 FrontEnd_DestroyManagers(Word self) { return callVia<s32>(k3_004DA650, 0x4DA650, self); }
inline s32 Game_TeardownSessionState(Word self) { return call<s32>(0x4DA780, self); }
inline CommonResourceCache* GameSingleton_00f8998c_GetOrCreate(Word self) { return call<CommonResourceCache*>(0x4DC200, self); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline s32 Game_ApplyCommandLineOptions(Word self) { return call<s32>(0x4E27E0, self); }
inline Object_33* CheatMenuScreen_Construct(Word self) { return call<Object_33*>(0x51F990, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MenuPromptScreen_DismissSlot(Word self, Word a1) { return call<s32>(0x532A20, self, {a1}); }
inline Object_32* FrameStatsScreen_Construct(Word self) { return call<Object_32*>(0x53BA10, self); }
inline Object_34* MainMenuCommandOwner_Construct(Word self) { return callVia<Object_34*>(k3_0054A8D0, 0x54A8D0, self); }
inline s32 LoadingScreen_ReportProgress(Word a1) { return callVia<s32>(k3_0057BEC0, 0x57BEC0, 0, {a1}); }
inline s32 MultiErrorScreen_SetErrorCode(Word self, Word a1) { return call<s32>(0x5D2E70, self, {a1}); }
inline Object_15* PleaseWaitScreen_Construct(Word self) { return call<Object_15*>(0x60D290, self); }
inline bool function_6529E0(Word self) { return callVia<bool>(k3_006529E0, 0x6529E0, self); }
inline s32 MultiMenu_ClosePauseInterface(Word self) { return callVia<s32>(k3_006882A0, 0x6882A0, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, 0x688C70, self); }
inline s32 MultiMenu_UpdateOnlineInterface(Word self) { return callVia<s32>(k3_006890B0, 0x6890B0, self); }
inline s32 AwardTracker_ReloadHintTables(Word self) { return callVia<s32>(k3_006921B0, 0x6921B0, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 InputConfiguration_Load(Word self, Word ebx_) { return callWith<s32>(0x698A10, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_6AD180() { return call<s32>(0x6AD180, 0); }
inline Object_21* MissionEntityNameMap_Construct(Word self) { return callVia<Object_21*>(k3_006AFE80, 0x6AFE80, self); }
inline s32 AchievementTable_Load(Word self) { return callVia<s32>(k3_006B9450, 0x6B9450, self); }
inline s32 function_76A750() { return call<s32>(0x76A750, 0); }
inline s32 Session_BroadcastQueuedMessages(Word self) { return callVia<s32>(k3_0076C500, 0x76C500, self); }
inline s32 MissionLuaHost_ReleaseMachine(Word self) { return callVia<s32>(k3_008844F0, 0x8844F0, self); }
inline s32 MissionLuaHost_Initialize(Word self) { return callVia<s32>(k3_00884BE0, 0x884BE0, self); }
inline s32 MissionLua_RunGlobalScriptFolders(Word self) { return call<s32>(0x886900, self); }
inline s32 Settings_SetXboxCompatibilityMode(Word self, Word a1) { return callVia<s32>(k3_008D44C0, 0x8D44C0, self, {a1}); }
inline bool SzurkeNyil_ContainsUnit(Word self, Word a1) { return call<bool>(0x8DDF90, self, {a1}); }
inline s32 CommonResourceCache_Preload(Word self) { return call<s32>(0x8FAFC0, self); }
inline s32 function_91B2E0(Word self) { return callVia<s32>(k3_0091B2E0, 0x91B2E0, self); }
inline Object_20* ScoringManager_Construct(Word self) { return callVia<Object_20*>(k3_0091D640, 0x91D640, self); }
inline s32 GuiSoundSet_Init(Word self) { return call<s32>(0x940EC0, self); }
inline s32 EntityIdTable_Reset(Word self) { return callVia<s32>(k3_00951560, 0x951560, self); }
}
}
