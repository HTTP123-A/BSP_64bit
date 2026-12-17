// xmission4d7d50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission4d7d50e_types.h"

namespace game::xmission4d7d50e {
constexpr u32 kFunction_4C6880 = game::exe::fn::shared::fn_4C6880;
constexpr u32 kFunction_696590 = game::exe::fn::shared::fn_696590;
constexpr u32 kFunction_Game_InputDeadlineCallback = game::exe::fn::camera::BSP_Game_InputDeadlineCallback;
constexpr u32 kFunction_GuiInput_ReadPointerActivation = game::exe::fn::camera::BSP_GuiInput_ReadPointerActivation;
constexpr u32 kFunction_GuiListbox_ReadDefaultInput = game::exe::fn::camera::BSP_GuiListbox_ReadDefaultInput;
constexpr u32 kFunction_GuiSound_RequestSelectionFlags = game::exe::fn::hud::BSP_GuiSound_RequestSelectionFlags;
constexpr u32 kFunction_PromptResult_LeaveSession = game::exe::fn::network::BSP_PromptResult_LeaveSession_004d7b50;
constexpr u32 kFunction_PromptResult_LeaveSession_ = game::exe::fn::network::BSP_PromptResult_LeaveSession_004d7b10;
constexpr u32 kTable_GameRecord = game::exe::var::rdata::rdata_CE7AAC;   // table of functions
constexpr u32 kText_ButtonLamp_Icon = game::exe::var::text::ButtonLamp_Icon;   // "ButtonLamp_Icon"
constexpr u32 kText_ButtonText_Text = game::exe::var::text::ButtonText_Text;   // "ButtonText_Text"
constexpr u32 kText_Effects_Flares_Textures = game::exe::var::text::Effects_Flares_Textures;   // "Effects\Flares\Textures\"
constexpr u32 kText_Effects_Numbers = game::exe::var::text::Effects_Numbers;   // "Effects\Numbers\"
constexpr u32 kText_Effects_Traceline = game::exe::var::text::Effects_Traceline;   // "Effects\Traceline\"
constexpr u32 kText_FE_multi_terminated = game::exe::var::text::FE_multi_terminated;   // "FE.multi_terminated"
constexpr u32 kText_FE_multi_terminated_client = game::exe::var::text::FE_multi_terminated_client;   // "FE.multi_terminated_client"
constexpr u32 kText_GGame_MultiInterfaceUpdate_SCENE_AUTO_TE = game::exe::var::text::GGame_MultiInterfaceUpdate_SCENE_AUTO_TE;   // "GGame::MultiInterfaceUpdate() -> SCENE_AUTO_TERM"
constexpr u32 kText_GGame_MultiInterfaceUpdate_SCENE_TERM = game::exe::var::text::GGame_MultiInterfaceUpdate_SCENE_TERM;   // "GGame::MultiInterfaceUpdate() -> SCENE_TERM"
constexpr u32 kText_GGame_OnDestroy = game::exe::var::text::GGame_OnDestroy;   // "GGame::OnDestroy()"
constexpr u32 kText_GGame_OnInit = game::exe::var::text::GGame_OnInit;   // "GGame::OnInit"
constexpr u32 kText_GGame_OnInitOnce = game::exe::var::text::GGame_OnInitOnce;   // "GGame::OnInitOnce"
constexpr u32 kText_Particles_Textures = game::exe::var::text::Particles_Textures;   // "Particles\Textures\"
constexpr u32 kText_Scripts_global_luaMW_init_lua = game::exe::var::text::Scripts_global_luaMW_init_lua;   // "Scripts\global\luaMW_init.lua"
constexpr u32 kText_ingame_multi_gameclosed = game::exe::var::text::ingame_multi_gameclosed;   // "ingame.multi_gameclosed"
constexpr u32 kText_ingame_multi_gameclosed_xbox = game::exe::var::text::ingame_multi_gameclosed_xbox;   // "ingame.multi_gameclosed_xbox"
constexpr u32 kText_interface__Common_lua = game::exe::var::text::interface_Common_lua;   // "interface/_Common.lua"
constexpr u32 kText_interface_textures_common_ats = game::exe::var::text::interface_textures_common_ats;   // "interface/textures/common.ats"
inline Ref<Object_22>& g_E18678 = global<Ref<Object_22>>(game::exe::var::data::data_E18678);
inline Ref<Object_23>& g_E1867C = global<Ref<Object_23>>(game::exe::var::data::data_E1867C);
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(game::exe::var::theGame);
inline Ref<Object_33>& g_E18DB0 = global<Ref<Object_33>>(game::exe::var::data::data_E18DB0);
inline Ref<Object_34>& g_E1930C = global<Ref<Object_34>>(game::exe::var::helpBar);
inline Ref<Object_15>& g_E19698 = global<Ref<Object_15>>(game::exe::var::menu::pleaseWait);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<Object_30>& g_E198BC = global<Ref<Object_30>>(game::exe::var::menu::destroyAttractValue);
inline Ref<Object_6>& g_E198C4 = global<Ref<Object_6>>(game::exe::var::view);
inline s32& g_E19900 = global<s32>(game::exe::var::mission::awards);
inline Ref<MenuPromptScreen>& g_F1B038 = global<Ref<MenuPromptScreen>>(game::exe::var::data::data_F1B038);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
inline u8& g_F88A31 = global<u8>(game::exe::var::data::data_F88A31);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_39>& g_F89A54 = global<Ref<Object_39>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_38>& g_F89AA8 = global<Ref<Object_38>>(game::exe::var::data::secondUnitTable);
inline Ref<Object_10>& g_F8A2FC = global<Ref<Object_10>>(game::exe::var::networkSession);
inline Ref<Object_14>& g_F8ABE8 = global<Ref<Object_14>>(game::exe::var::users);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(game::exe::var::inputDevices);
inline s32& g_F8BBFC = global<s32>(game::exe::var::input::afterUpdate);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
namespace exe {
inline bool OnlineSystem_Create() { return callVia<bool>(k3_00992A50, game::exe::fn::other::BSP_OnlineSystem_Create, 0); }
inline bool OnlineSystem_Destroy() { return callVia<bool>(k3_00992AC0, game::exe::fn::other::BSP_OnlineSystem_Destroy, 0); }
inline s32 InputBackend_ConfigureClass(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A917E0, game::exe::fn::camera::BSP_InputBackend_ConfigureClass, self, {a1, a2, a3}); }
inline s32 function_A9AC60(Word self) { return callVia<s32>(k3_00A9AC60, game::exe::fn::mission::fn_A9AC60, self); }
inline s32 function_A9AC80(Word self) { return callVia<s32>(k3_00A9AC80, game::exe::fn::mission::fn_A9AC80, self); }
inline s32 GuiManager_SetSafeZoneVisible(Word self, Word a1) { return callVia<s32>(k3_00AA2110, game::exe::fn::hud::BSP_GuiManager_SetSafeZoneVisible, self, {a1}); }
inline s32 Gui_SetPointerActivationReader(Word self) { return callVia<s32>(k3_00AA6BE0, game::exe::fn::hud::BSP_Gui_SetPointerActivationReader, self); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiButton_SetSelectionCallback(Word self) { return callVia<s32>(k3_00AAB5E0, game::exe::fn::hud::BSP_GuiButton_SetSelectionCallback, self); }
inline s32 TextureAtlas_LoadDirectory(Word a1) { return callVia<s32>(k3_00AEFF40, game::exe::fn::render::BSP_TextureAtlas_LoadDirectory, 0, {a1}); }
inline s32 TextureAtlas_Load(Word self, Word a1) { return callVia<s32>(k3_00AF0060, game::exe::fn::scene::loadAtlas, self, {a1}); }
inline s32 LuaStateOwner_ConstructBorrowedWithDoFile(Word self, Word a1) { return callVia<s32>(k3_00B65E20, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowedWithDoFile, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B65E80, game::exe::fn::mission::closeScripts, self); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaGlobals_ResetUnlessLoaded_Provisional(Word self) { return callVia<s32>(k3_00B6D3C0, game::exe::fn::script::BSP_LuaGlobals_ResetUnlessLoaded_Provisional, self); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, game::exe::fn::other::BSP_FileBlock_Destroy, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, game::exe::fn::other::BSP_FileBlock_Construct, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 GameSettings_GetSingleton(Word self) { return callVia<s32>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 GameTuning_GetSingleton(Word self) { return callVia<s32>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 SceneDatabase_CreateSingleton() { return callVia<s32>(k3_0046F350, game::exe::fn::app::BSP_SceneDatabase_CreateSingleton, 0); }
inline s32 SceneDatabase_DestroySingleton() { return callVia<s32>(k3_0046F3E0, game::exe::fn::app::BSP_SceneDatabase_DestroySingleton, 0); }
inline s32 SoldierGlobals_GetSingleton(Word self) { return callVia<s32>(k3_00485520, game::exe::fn::scene::soldierSettings, self); }
inline s32 GameClassRegistry_ClearGlobals() { return callVia<s32>(k3_004A9AC0, game::exe::fn::other::BSP_GameClassRegistry_ClearGlobals, 0); }
inline s32 PlanePartClasses_LoadGlobals() { return callVia<s32>(k3_004A9BD0, game::exe::fn::planes::BSP_PlanePartClasses_LoadGlobals, 0); }
inline s32 ShipExplosion_LoadGlobals() { return callVia<s32>(k3_004AF290, game::exe::fn::ships::BSP_ShipExplosion_LoadGlobals, 0); }
inline bool Session_IsClientStage3Or4(Word self) { return callVia<bool>(k3_004B61C0, game::exe::fn::network::BSP_Session_IsClientStage3Or4, self); }
inline s32 MultiplayerInterface_ApplyPendingSize(Word self) { return callVia<s32>(k3_004BDF50, game::exe::fn::network::BSP_MultiplayerInterface_ApplyPendingSize, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline Object_27* FrontEndFrame_GetOrCreate(Word self) { return callVia<Object_27*>(k3_004C1AC0, game::exe::fn::menu::frameOwner, self); }
inline GuiSoundSet* SoundRequestQueue_GetSingleton(Word self) { return callVia<GuiSoundSet*>(k3_004C1B90, game::exe::fn::sound::requests, self); }
inline s32 GameSingleton_00f8aafc_GetOrCreate(Word self) { return callVia<s32>(k3_004C1C50, game::exe::fn::gameSingleton::classPairsGetOrCreate, self); }
inline s32 GameSingleton_00e19a64_GetOrCreate(Word self) { return callVia<s32>(k3_004C1D10, game::exe::fn::app::BSP_GameSingleton_00e19a64_GetOrCreate, self); }
inline s32 Game_UpdatePlayerSlotUnitFlags(Word self) { return callVia<s32>(k3_004C3A80, game::exe::fn::other::BSP_Game_UpdatePlayerSlotUnitFlags, self); }
inline s32 Game_OnInitTitle(Word self) { return callVia<s32>(k3_004C9A70, game::exe::fn::mission::showTitle, self); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, game::exe::fn::session::setCinematic, self, {a1, a2, a3}); }
inline s32 Game_CreateEnumRegistryAndUniverseLibrary() { return callVia<s32>(k3_004D3040, game::exe::fn::other::BSP_Game_CreateEnumRegistryAndUniverseLibrary, 0); }
inline s32 Game_EnqueueStateRequest(Word self, Word a1) { return callVia<s32>(k3_004D3ED0, game::exe::fn::mission::addState, self, {a1}); }
inline s32 GameSingleton_00f8a71c_GetOrCreate(Word self) { return callVia<s32>(k3_004D6CE0, game::exe::fn::app::BSP_GameSingleton_00f8a71c_GetOrCreate, self); }
inline s32 Game_ShowSessionLostMessage(Word self, Word a1) { return callVia<s32>(k3_004D7BA0, game::exe::fn::network::BSP_Game_ShowSessionLostMessage, self, {a1}); }
inline s32 FrontEnd_DestroyManagers(Word self) { return callVia<s32>(k3_004DA650, game::exe::fn::other::BSP_FrontEnd_DestroyManagers, self); }
inline s32 Game_TeardownSessionState(Word self) { return callVia<s32>(k3_004DA780, game::exe::fn::network::BSP_Game_TeardownSessionState, self); }
inline CommonResourceCache* GameSingleton_00f8998c_GetOrCreate(Word self) { return callVia<CommonResourceCache*>(k3_004DC200, game::exe::fn::app::BSP_GameSingleton_00f8998c_GetOrCreate, self); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 Game_ApplyCommandLineOptions(Word self) { return callVia<s32>(k3_004E27E0, game::exe::fn::other::BSP_Game_ApplyCommandLineOptions, self); }
inline Object_33* CheatMenuScreen_Construct(Word self) { return callVia<Object_33*>(k3_0051F990, game::exe::fn::hud::BSP_CheatMenuScreen_Construct, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MenuPromptScreen_DismissSlot(Word self, Word a1) { return callVia<s32>(k3_00532A20, game::exe::fn::menu::dismissPrompt, self, {a1}); }
inline Object_32* FrameStatsScreen_Construct(Word self) { return callVia<Object_32*>(k3_0053BA10, game::exe::fn::app::BSP_FrameStatsScreen_Construct, self); }
inline Object_34* MainMenuCommandOwner_Construct(Word self) { return callVia<Object_34*>(k3_0054A8D0, game::exe::fn::hud::BSP_MainMenuCommandOwner_Construct, self); }
inline s32 LoadingScreen_ReportProgress(Word a1) { return callVia<s32>(k3_0057BEC0, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, 0, {a1}); }
inline s32 MultiErrorScreen_SetErrorCode(Word self, Word a1) { return callVia<s32>(k3_005D2E70, game::exe::fn::other::BSP_MultiErrorScreen_SetErrorCode, self, {a1}); }
inline Object_15* PleaseWaitScreen_Construct(Word self) { return callVia<Object_15*>(k3_0060D290, game::exe::fn::other::BSP_PleaseWaitScreen_Construct, self); }
inline bool function_6529E0(Word self) { return callVia<bool>(k3_006529E0, game::exe::fn::shared::fn_6529E0, self); }
inline s32 MultiMenu_ClosePauseInterface(Word self) { return callVia<s32>(k3_006882A0, game::exe::fn::hud::BSP_MultiMenu_ClosePauseInterface, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, self); }
inline s32 MultiMenu_UpdateOnlineInterface(Word self) { return callVia<s32>(k3_006890B0, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface, self); }
inline s32 AwardTracker_ReloadHintTables(Word self) { return callVia<s32>(k3_006921B0, game::exe::fn::other::BSP_AwardTracker_ReloadHintTables, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 InputConfiguration_Load(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::inputConfiguration::load, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_6AD180() { return callVia<s32>(k3_006AD180, game::exe::fn::mission::fn_6AD180, 0); }
inline Object_21* MissionEntityNameMap_Construct(Word self) { return callVia<Object_21*>(k3_006AFE80, game::exe::fn::script::BSP_MissionEntityNameMap_Construct, self); }
inline s32 AchievementTable_Load(Word self) { return callVia<s32>(k3_006B9450, game::exe::fn::other::BSP_AchievementTable_Load, self); }
inline s32 function_76A750() { return callVia<s32>(k3_0076A750, game::exe::fn::mission::fn_76A750, 0); }
inline s32 Session_BroadcastQueuedMessages(Word self) { return callVia<s32>(k3_0076C500, game::exe::fn::network::BSP_Session_BroadcastQueuedMessages, self); }
inline s32 MissionLuaHost_ReleaseMachine(Word self) { return callVia<s32>(k3_008844F0, game::exe::fn::script::BSP_MissionLuaHost_ReleaseMachine, self); }
inline s32 MissionLuaHost_Initialize(Word self) { return callVia<s32>(k3_00884BE0, game::exe::fn::script::BSP_MissionLuaHost_Initialize, self); }
inline s32 MissionLua_RunGlobalScriptFolders(Word self) { return callVia<s32>(k3_00886900, game::exe::fn::script::BSP_MissionLua_RunGlobalScriptFolders, self); }
inline s32 Settings_SetXboxCompatibilityMode(Word self, Word a1) { return callVia<s32>(k3_008D44C0, game::exe::fn::mission::setXboxCompatible, self, {a1}); }
inline bool SzurkeNyil_ContainsUnit(Word self, Word a1) { return callVia<bool>(k3_008DDF90, game::exe::fn::hud::isTarget, self, {a1}); }
inline s32 CommonResourceCache_Preload(Word self) { return callVia<s32>(k3_008FAFC0, game::exe::fn::files::BSP_CommonResourceCache_Preload, self); }
inline s32 function_91B2E0(Word self) { return callVia<s32>(k3_0091B2E0, game::exe::fn::mission::MissionPlayerRecords_LoadScoring, self); }
inline Object_20* ScoringManager_Construct(Word self) { return callVia<Object_20*>(k3_0091D640, game::exe::fn::other::BSP_ScoringManager_Construct, self); }
inline s32 GuiSoundSet_Init(Word self) { return callVia<s32>(k3_00940EC0, game::exe::fn::hud::BSP_GuiSoundSet_Init, self); }
inline s32 EntityIdTable_Reset(Word self) { return callVia<s32>(k3_00951560, game::exe::fn::other::BSP_EntityIdTable_Reset, self); }
}
}
