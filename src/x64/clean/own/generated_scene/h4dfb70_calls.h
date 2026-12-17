#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4dfb70_types.h"

namespace game::h4dfb70 {
constexpr u32 kText_Ally = game::exe::var::text::Ally;   // "_Ally"
constexpr u32 kText_DL_Content_0000062 = game::exe::var::text::DL_Content_0000062;   // "DL_Content_0000062"
constexpr u32 kText_GvSpace_Init = game::exe::var::text::GvSpace_Init;   // "GvSpace_Init"
constexpr u32 kText_Jp = game::exe::var::text::Jp;   // "_Jp"
constexpr u32 kText_Scene_initialization_failed = game::exe::var::text::Scene_initialization_failed;   // "Scene initialization failed"
constexpr u32 kText_Warnings = game::exe::var::text::Warnings_CE7E5C;   // "Warnings_"
constexpr u32 kText_Warnings_englishauthentic = game::exe::var::text::Warnings_englishauthentic;   // "Warnings_englishauthentic"
constexpr u32 kTable_LoadedMessage = game::exe::var::rdata::gameUpdateDeviceWaitScreenVtable;   // table of functions
constexpr u32 kText_Empty = game::exe::var::strings::empty;   // ""
constexpr u32 kEmptyText = game::exe::var::data::data_E18B1C;   // the empty text of String
constexpr u32 kText_Separator = game::exe::var::rdata::rdata_CE4BFC;
constexpr u32 kGameSettings = game::exe::var::settingsObject;
constexpr u32 kText__1 = game::exe::var::rdata::rdata_CE7EC0;   // "1_"
constexpr u32 kText__3 = game::exe::var::rdata::rdata_CE7E90;   // "3_"
constexpr u32 kText__4 = game::exe::var::rdata::rdata_CE4EC8;   // "4_"
constexpr u32 kText__5 = game::exe::var::rdata::rdata_CE7E78;   // "5_"
constexpr u32 kText__6 = game::exe::var::rdata::rdata_CE7E74;   // "6_"
constexpr u32 kText_collectgarbage_collect = game::exe::var::text::collectgarbage_collect;   // "collectgarbage("collect")"
constexpr u32 kText_dummy_DO_NOT_USE = game::exe::var::text::dummy_DO_NOT_USE;   // "dummy DO NOT USE"
constexpr u32 kText_loading_screen_reload = game::exe::var::text::loading_screen_reload;   // "loading_screen_reload"
constexpr u32 kText_loading_screen_scene = game::exe::var::text::loading_screen_scene;   // "loading_screen_scene"
constexpr u32 kText_luaEngineMovieInit = game::exe::var::text::luaEngineMovieInit;   // "luaEngineMovieInit"
constexpr u32 kText_luaPrecacheUnits = game::exe::var::text::luaPrecacheUnits;   // "luaPrecacheUnits"
constexpr u32 kText_luaStageInit = game::exe::var::text::luaStageInit;   // "luaStageInit"
constexpr u32 kText_luaStageInitMulti = game::exe::var::text::luaStageInitMulti;   // "luaStageInitMulti"
constexpr u32 kText_recon = game::exe::var::text::recon;   // "recon"
constexpr u32 kText_thisTable = game::exe::var::text::thisTable;   // "thisTable"
constexpr u32 kText_this_will_not_work = game::exe::var::text::this_will_not_work;   // "this_will_not_work"
inline float& g_E08178 = global<float>(game::exe::var::reloadSpeed);
inline u8& g_E0AF20 = global<u8>(game::exe::var::unitLife::deathsAreSent);
inline u8& g_E0E2FC = global<u8>(game::exe::var::script::landingCraftKeepGoingValue);
inline float& g_E0E35C = global<float>(game::exe::var::ai::weightMul);
inline s32& g_E18680 = global<s32>(game::exe::var::mission::unitStock);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline u8& g_E188BD = global<u8>(game::exe::var::data::data_E188BD);
inline Ref<RecordHolder>& g_E198AC = global<Ref<RecordHolder>>(game::exe::var::menus::main);
inline Ref<Deletable>& g_E198B4 = global<Ref<Deletable>>(game::exe::var::menus::network);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
inline s32& g_F1B038 = global<s32>(game::exe::var::data::data_F1B038);
inline u8& g_F874FD = global<u8>(game::exe::var::anyHoming);
inline Ref<char>& g_F88A38 = global<Ref<char>>(game::exe::var::data::data_F88A38);
inline Ref<ModeHolder>& g_F8A2FC = global<Ref<ModeHolder>>(game::exe::var::networkSession);
inline Ref<ReconView>& g_F8BBCC = global<Ref<ReconView>>(game::exe::var::mission::dialogs);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(game::exe::var::mission::sounds);
inline Ref<InputOwner>& g_F8BBF4 = global<Ref<InputOwner>>(game::exe::var::inputDevices);
inline s32& g_F8BC4C = global<s32>(game::exe::var::mission::translator);
inline Ref<Deletable>& g_F8D394 = global<Ref<Deletable>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 AiController_Create() { return callVia<s32>(k3_00A32350, game::exe::fn::hud::BSP_AiController_Create, 0); }
inline s32 SoundManager_ApplyGlobalLevel(Word self, Word a1) { return callVia<s32>(k3_00A7A440, game::exe::fn::mission::setLoudness, self, {a1}); }
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline void Localization_ReloadTables(Word self, Word a1) { callVia<u32>(k3_00AA06D0, game::exe::fn::localization::reloadTables, self, {a1}); }
inline s32 Localization_RegisterTableName(Word self, Word a1) { return callVia<s32>(k3_00AA0D30, game::exe::fn::localization::registerTableName, self, {a1}); }
inline s32 GuiAnimatedValue_Restart(Word self, Word a1) { return callVia<s32>(k3_00AA0E20, game::exe::fn::models::BSP_GuiAnimatedValue_Restart, self, {a1}); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsFunction(Word self) { return callVia<bool>(k3_00B66200, game::exe::fn::script::BSP_LuaObject_IsFunction, self); }
inline s32 LuaObject_SetNil(Word self, Word a1) { return callVia<s32>(k3_00B67350, game::exe::fn::mission::setNilAtName, self, {a1}); }
inline s32 LuaObject_SetNewTable(Word self, Word a1) { return callVia<s32>(k3_00B67580, game::exe::fn::mission::setTableAtName, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, game::exe::fn::other::BSP_FileBlock_Destroy, self); }
inline FileBlock* FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<FileBlock*>(k3_00BE0A30, game::exe::fn::other::BSP_FileBlock_Construct, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 SizedStoragePool_GetSingleton(Word self) { return callVia<s32>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 AvoidZoneManager_GetSingleton(Word self) { return callVia<s32>(k3_004218E0, game::exe::fn::zones::all, self); }
inline s32 AvoidZoneManager_RebuildFromScene(Word self) { return callVia<s32>(k3_00424D00, game::exe::fn::ai::BSP_AvoidZoneManager_RebuildFromScene, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 DeviceClassRegistry_ClearLuaClassTables() { return callVia<s32>(k3_004423A0, game::exe::fn::weapons::BSP_DeviceClassRegistry_ClearLuaClassTables, 0); }
inline s32 Game_CallLuaEntryPointThreadSafe(Word self, Word a1, Word a2) { return callVia<s32>(k3_0045F440, game::exe::fn::script::BSP_Game_CallLuaEntryPointThreadSafe, self, {a1, a2}); }
inline s32 Game_CallLuaEntryPointForced(Word self, Word a1, Word a2) { return callVia<s32>(k3_0045F520, game::exe::fn::script::BSP_Game_CallLuaEntryPointForced, self, {a1, a2}); }
inline s32 SceneFile_Read(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_0046DF00, game::exe::fn::files::BSP_SceneFile_Read, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 BuoyClass_ResetLuaTable() { return callVia<s32>(k3_00474200, game::exe::fn::script::BSP_BuoyClass_ResetLuaTable, 0); }
inline s32 CloudClass_ResetLuaTable() { return callVia<s32>(k3_00476410, game::exe::fn::script::BSP_CloudClass_ResetLuaTable, 0); }
inline s32 PlanePartClass_ClearLuaGlobal() { return callVia<s32>(k3_004A7120, game::exe::fn::planes::BSP_PlanePartClass_ClearLuaGlobal, 0); }
inline s32 SoldierClass_ClearLuaGlobal() { return callVia<s32>(k3_004AF930, game::exe::fn::script::BSP_SoldierClass_ClearLuaGlobal, 0); }
inline s32 WreckClass_ClearLuaGlobal() { return callVia<s32>(k3_004B1890, game::exe::fn::script::BSP_WreckClass_ClearLuaGlobal, 0); }
inline s32 Game_ResetParticipantTable(Word self) { return callVia<s32>(k3_004BB160, game::exe::fn::other::BSP_Game_ResetParticipantTable, self); }
inline Player* Game_ClaimParticipantRecord(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callVia<Player*>(k3_004BB440, game::exe::fn::other::BSP_Game_ClaimParticipantRecord, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 InputManager_GetSingleton(Word self) { return callVia<s32>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 GuiManager_GetOrCreate(Word self) { return callVia<s32>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 STL_GameTree_DestroySubtree_N18(Word self, Word a1) { return callVia<s32>(k3_004C18D0, game::exe::fn::other::STL_GameTree_DestroySubtree_N18_004C18D0, self, {a1}); }
inline s32 FrontEndFrame_GetOrCreate(Word self) { return callVia<s32>(k3_004C1AC0, game::exe::fn::menu::frameOwner, self); }
inline Hints* ProfileHintsOwner_GetSingleton(Word self) { return callVia<Hints*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline s32 function_4C1FF0(Word self, Word a1) { return callVia<s32>(k3_004C1FF0, game::exe::fn::other::fn_4C1FF0, self, {a1}); }
inline s32 Game_AssignPartyPlayerSlots(Word self, Word a1) { return callVia<s32>(k3_004C3840, game::exe::fn::mission::shareUnits, self, {a1}); }
inline s32 Game_BuildLocalPlayerUnitLists(Word self) { return callVia<s32>(k3_004C3CB0, game::exe::fn::mission::listLocalUnits, self); }
inline s32 FrontEndFrame_SelectDefault() { return callVia<s32>(k3_004C9680, game::exe::fn::pause::leave, 0); }
inline s32 Game_ApplyInGameInterface(Word self, Word a1) { return callVia<s32>(k3_004C9CA0, game::exe::fn::mission::showMissionHud, self, {a1}); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, game::exe::fn::session::setCinematic, self, {a1, a2, a3}); }
inline String* Scene_DeriveShortName(Word self, Word edx_, Word a1) { return callRegistersVia<String*>(k3_004CD7F0, game::exe::fn::other::BSP_Scene_DeriveShortName, self, edx_, {a1}); }
inline s32 NativeStringSet_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_004CEC60, game::exe::fn::other::BSP_NativeStringSet_EraseSubtree, self, {a1}); }
inline s32 Game_RefillScriptedNameList(Word self) { return callVia<s32>(k3_004D30F0, game::exe::fn::script::BSP_Game_RefillScriptedNameList, self); }
inline s32 Game_LoadSceneContents(Word self) { return callVia<s32>(k3_004D4DF0, game::exe::fn::other::BSP_Game_LoadSceneContents, self); }
inline s32 Game_ConstructGlobalSubsystems(Word self) { return callVia<s32>(k3_004DC6A0, game::exe::fn::other::BSP_Game_ConstructGlobalSubsystems, self); }
inline s32 Game_ConstructWorld(Word self) { return callVia<s32>(k3_004DE610, game::exe::fn::other::BSP_Game_ConstructWorld, self); }
inline s32 SceneDatabase_RegisterEntityClasses() { return callVia<s32>(k3_004F2800, game::exe::fn::other::BSP_SceneDatabase_RegisterEntityClasses, 0); }
inline s32 FrontEndFrame_SelectLayoutSet(Word self, Word a1, Word a2) { return callVia<s32>(k3_00518250, game::exe::fn::app::BSP_FrontEndFrame_SelectLayoutSet, self, {a1, a2}); }
inline s32 LoadingScreen_End() { return callVia<s32>(k3_0057C250, game::exe::fn::other::BSP_LoadingScreen_End, 0); }
inline s32 LoadingScreen_Begin(Word self) { return callVia<s32>(k3_0057CB60, game::exe::fn::other::BSP_LoadingScreen_Begin, self); }
inline s32 function_57D0C0() { return callVia<s32>(k3_0057D0C0, game::exe::fn::other::fn_57D0C0, 0); }
inline s32 MenuRecords_FindForEntryKind(Word self) { return callVia<s32>(k3_005D7070, game::exe::fn::hud::BSP_MenuRecords_FindForEntryKind, self); }
inline void Game_SyncLobbySettingsFromLua() { callVia<u32>(k3_005E2F00, game::exe::fn::script::BSP_Game_SyncLobbySettingsFromLua, 0); }
inline s32 MissionStats_ResetForMission(Word self) { return callVia<s32>(k3_00626930, game::exe::fn::script::BSP_MissionStats_ResetForMission, self); }
inline void InGameHudRoot_ForceSelectUnit(Word self) { callVia<u32>(k3_006485A0, game::exe::fn::inGameHudRoot::forceSelectUnit, self); }
inline s32 FrontEndManager_DeactivateAndHideScreens(Word self) { return callVia<s32>(k3_006878F0, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006, self); }
inline InGameInterface* InGameInterface_Construct(Word self) { return callVia<InGameInterface*>(k3_0068A990, game::exe::fn::other::BSP_InGameInterface_Construct, self); }
inline s32 Game_ClearMissionLuaGlobals() { return callVia<s32>(k3_006AD600, game::exe::fn::script::BSP_Game_ClearMissionLuaGlobals, 0); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline s32 MarkerClasses_ResetLuaTable() { return callVia<s32>(k3_006D74B0, game::exe::fn::script::BSP_MarkerClasses_ResetLuaTable, 0); }
inline s32 BulletClasses_ReloadFromLua() { return callVia<s32>(k3_006E9C50, game::exe::fn::weapons::BSP_BulletClasses_ReloadFromLua, 0); }
inline s32 MessageManager_LoadMessages(Word self, Word a1) { return callVia<s32>(k3_007065E0, game::exe::fn::other::BSP_MessageManager_LoadMessages, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_PurgeNetEntityMessages(Word self) { return callVia<s32>(k3_0076DA60, game::exe::fn::network::BSP_Session_PurgeNetEntityMessages, self); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
inline s32 Replication_DrainChildQueues() { return callVia<s32>(k3_0077F5E0, game::exe::fn::other::BSP_Replication_DrainChildQueues, 0); }
inline bool Profile_OwnsContentId(Word self, Word a1) { return callVia<bool>(k3_007F8890, game::exe::fn::files::BSP_Profile_OwnsContentId, self, {a1}); }
inline s32 NoseArt_LoadTextures(Word self) { return callVia<s32>(k3_007FA2D0, game::exe::fn::render::BSP_NoseArt_LoadTextures, self); }
inline u32 Recon_EnsureSlot(Word self) { return callVia<u32>(k3_008053C0, game::exe::fn::entity::knowledgeOf, self); }
inline s32 Recon_RebuildSlotLists(Word self) { return callVia<s32>(k3_008073C0, game::exe::fn::planes::rebuildSightings, self); }
inline s32 Recon_ForceRefreshNow() { return callVia<s32>(k3_00807A50, game::exe::fn::recon::forceRefreshNow, 0); }
inline s32 Stationary_ResetLuaClassTable() { return callVia<s32>(k3_0084EB60, game::exe::fn::script::BSP_Stationary_ResetLuaClassTable, 0); }
inline s32 Effects_ClearLuaTable() { return callVia<s32>(k3_00869D20, game::exe::fn::script::BSP_Effects_ClearLuaTable, 0); }
inline s32 MissionClock_ResetState(Word a1) { return callVia<s32>(k3_00874640, game::exe::fn::script::BSP_MissionClock_ResetState, 0, {a1}); }
inline void MissionScript_RunFile(Word self, Word a1) { callVia<u32>(k3_008860B0, game::exe::fn::script::BSP_MissionScript_RunFile, self, {a1}); }
inline s32 GameSettings_GetLanguageName(Word self) { return callVia<s32>(k3_008D4870, game::exe::fn::other::BSP_GameSettings_GetLanguageName, self); }
inline void GameSettings_SelectLanguageByName(Word self, Word a1) { callVia<u32>(k3_008D56C0, game::exe::fn::other::BSP_GameSettings_SelectLanguageByName, self, {a1}); }
inline s32 GameSettings_CollectLanguageNames(Word a1) { return callVia<s32>(k3_008D76C0, game::exe::fn::other::BSP_GameSettings_CollectLanguageNames, 0, {a1}); }
inline s32 split_command_line(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0094EC70, game::exe::fn::other::split_command_line_0094ec70, self, edx_, {a1}); }
inline s32 EntityIdTable_Reset(Word self) { return callVia<s32>(k3_00951560, game::exe::fn::other::BSP_EntityIdTable_Reset, self); }
inline s32 VehicleClass_MarkPartyRequired(Word self, Word edx_) { return callRegistersVia<s32>(k3_0095BA60, game::exe::fn::mission::needUnitClass, self, edx_); }
inline s32 VehicleClassRegistry_ClearLuaClassTables() { return callVia<s32>(k3_0095CA70, game::exe::fn::script::BSP_VehicleClassRegistry_ClearLuaClassTables, 0); }
}
}
