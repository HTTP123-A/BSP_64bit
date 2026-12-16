#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4dfb70_types.h"

namespace game::h4dfb70 {
constexpr u32 kText_Ally = 0xCE7E6C;   // "_Ally"
constexpr u32 kText_DL_Content_0000062 = 0xCE7E34;   // "DL_Content_0000062"
constexpr u32 kText_GvSpace_Init = 0xCE7E94;   // "GvSpace_Init"
constexpr u32 kText_Jp = 0xCE7E68;   // "_Jp"
constexpr u32 kText_Scene_initialization_failed = 0xCE7EA4;   // "Scene initialization failed"
constexpr u32 kText_Warnings = 0xCE7E5C;   // "Warnings_"
constexpr u32 kText_Warnings_englishauthentic = 0xCE7E18;   // "Warnings_englishauthentic"
constexpr u32 kTable_LoadedMessage = 0xCE74C8;   // table of functions
constexpr u32 kText_Empty = 0xCE3A0C;   // ""
constexpr u32 kEmptyText = 0xE18B1C;   // the empty text of String
constexpr u32 kText_Separator = 0xCE4BFC;
constexpr u32 kGameSettings = 0xF88980;
constexpr u32 kText__1 = 0xCE7EC0;   // "1_"
constexpr u32 kText__3 = 0xCE7E90;   // "3_"
constexpr u32 kText__4 = 0xCE4EC8;   // "4_"
constexpr u32 kText__5 = 0xCE7E78;   // "5_"
constexpr u32 kText__6 = 0xCE7E74;   // "6_"
constexpr u32 kText_collectgarbage_collect = 0xCE4DE0;   // "collectgarbage("collect")"
constexpr u32 kText_dummy_DO_NOT_USE = 0xCE7E48;   // "dummy DO NOT USE"
constexpr u32 kText_loading_screen_reload = 0xCE7ED8;   // "loading_screen_reload"
constexpr u32 kText_loading_screen_scene = 0xCE7EF0;   // "loading_screen_scene"
constexpr u32 kText_luaEngineMovieInit = 0xCE7E7C;   // "luaEngineMovieInit"
constexpr u32 kText_luaPrecacheUnits = 0xCE4EDC;   // "luaPrecacheUnits"
constexpr u32 kText_luaStageInit = 0xCE4ECC;   // "luaStageInit"
constexpr u32 kText_luaStageInitMulti = 0xCE4EB4;   // "luaStageInitMulti"
constexpr u32 kText_recon = 0xCE74A0;   // "recon"
constexpr u32 kText_thisTable = 0xCE7494;   // "thisTable"
constexpr u32 kText_this_will_not_work = 0xCE7EC4;   // "this_will_not_work"
inline float& g_E08178 = global<float>(0xE08178);
inline u8& g_E0AF20 = global<u8>(0xE0AF20);
inline u8& g_E0E2FC = global<u8>(0xE0E2FC);
inline float& g_E0E35C = global<float>(0xE0E35C);
inline s32& g_E18680 = global<s32>(0xE18680);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline u8& g_E188BD = global<u8>(0xE188BD);
inline Ref<RecordHolder>& g_E198AC = global<Ref<RecordHolder>>(0xE198AC);
inline Ref<Deletable>& g_E198B4 = global<Ref<Deletable>>(0xE198B4);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
inline s32& g_F1B038 = global<s32>(0xF1B038);
inline u8& g_F874FD = global<u8>(0xF874FD);
inline Ref<char>& g_F88A38 = global<Ref<char>>(0xF88A38);
inline Ref<ModeHolder>& g_F8A2FC = global<Ref<ModeHolder>>(0xF8A2FC);
inline Ref<ReconView>& g_F8BBCC = global<Ref<ReconView>>(0xF8BBCC);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
inline Ref<InputOwner>& g_F8BBF4 = global<Ref<InputOwner>>(0xF8BBF4);
inline s32& g_F8BC4C = global<s32>(0xF8BC4C);
inline Ref<Deletable>& g_F8D394 = global<Ref<Deletable>>(0xF8D394);
namespace exe {
inline s32 AiController_Create() { return call<s32>(0xA32350, 0); }
inline s32 SoundManager_ApplyGlobalLevel(Word self, Word a1) { return callVia<s32>(k3_00A7A440, 0xA7A440, self, {a1}); }
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline void Localization_ReloadTables(Word self, Word a1) { callVia<u32>(k3_00AA06D0, 0xAA06D0, self, {a1}); }
inline s32 Localization_RegisterTableName(Word self, Word a1) { return callVia<s32>(k3_00AA0D30, 0xAA0D30, self, {a1}); }
inline s32 GuiAnimatedValue_Restart(Word self, Word a1) { return call<s32>(0xAA0E20, self, {a1}); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsFunction(Word self) { return call<bool>(0xB66200, self); }
inline s32 LuaObject_SetNil(Word self, Word a1) { return call<s32>(0xB67350, self, {a1}); }
inline s32 LuaObject_SetNewTable(Word self, Word a1) { return call<s32>(0xB67580, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, 0xBDCB30, self); }
inline FileBlock* FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<FileBlock*>(k3_00BE0A30, 0xBE0A30, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 SizedStoragePool_GetSingleton(Word self) { return call<s32>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 AvoidZoneManager_GetSingleton(Word self) { return call<s32>(0x4218E0, self); }
inline s32 AvoidZoneManager_RebuildFromScene(Word self) { return call<s32>(0x424D00, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 DeviceClassRegistry_ClearLuaClassTables() { return call<s32>(0x4423A0, 0); }
inline s32 Game_CallLuaEntryPointThreadSafe(Word self, Word a1, Word a2) { return callVia<s32>(k3_0045F440, 0x45F440, self, {a1, a2}); }
inline s32 Game_CallLuaEntryPointForced(Word self, Word a1, Word a2) { return callVia<s32>(k3_0045F520, 0x45F520, self, {a1, a2}); }
inline s32 SceneFile_Read(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x46DF00, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 BuoyClass_ResetLuaTable() { return callVia<s32>(k3_00474200, 0x474200, 0); }
inline s32 CloudClass_ResetLuaTable() { return callVia<s32>(k3_00476410, 0x476410, 0); }
inline s32 PlanePartClass_ClearLuaGlobal() { return callVia<s32>(k3_004A7120, 0x4A7120, 0); }
inline s32 SoldierClass_ClearLuaGlobal() { return callVia<s32>(k3_004AF930, 0x4AF930, 0); }
inline s32 WreckClass_ClearLuaGlobal() { return callVia<s32>(k3_004B1890, 0x4B1890, 0); }
inline s32 Game_ResetParticipantTable(Word self) { return callVia<s32>(k3_004BB160, 0x4BB160, self); }
inline Player* Game_ClaimParticipantRecord(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callVia<Player*>(k3_004BB440, 0x4BB440, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 InputManager_GetSingleton(Word self) { return call<s32>(0x4BEC00, self); }
inline s32 GuiManager_GetOrCreate(Word self) { return call<s32>(0x4C12B0, self); }
inline s32 STL_GameTree_DestroySubtree_N18(Word self, Word a1) { return call<s32>(0x4C18D0, self, {a1}); }
inline s32 FrontEndFrame_GetOrCreate(Word self) { return callVia<s32>(k3_004C1AC0, 0x4C1AC0, self); }
inline Hints* ProfileHintsOwner_GetSingleton(Word self) { return call<Hints*>(0x4C1E90, self); }
inline s32 function_4C1FF0(Word self, Word a1) { return call<s32>(0x4C1FF0, self, {a1}); }
inline s32 Game_AssignPartyPlayerSlots(Word self, Word a1) { return call<s32>(0x4C3840, self, {a1}); }
inline s32 Game_BuildLocalPlayerUnitLists(Word self) { return call<s32>(0x4C3CB0, self); }
inline s32 FrontEndFrame_SelectDefault() { return call<s32>(0x4C9680, 0); }
inline s32 Game_ApplyInGameInterface(Word self, Word a1) { return callVia<s32>(k3_004C9CA0, 0x4C9CA0, self, {a1}); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, 0x4CD0F0, self, {a1, a2, a3}); }
inline String* Scene_DeriveShortName(Word self, Word edx_, Word a1) { return callRegisters<String*>(0x4CD7F0, self, edx_, {a1}); }
inline s32 NativeStringSet_EraseSubtree(Word self, Word a1) { return call<s32>(0x4CEC60, self, {a1}); }
inline s32 Game_RefillScriptedNameList(Word self) { return call<s32>(0x4D30F0, self); }
inline s32 Game_LoadSceneContents(Word self) { return call<s32>(0x4D4DF0, self); }
inline s32 Game_ConstructGlobalSubsystems(Word self) { return call<s32>(0x4DC6A0, self); }
inline s32 Game_ConstructWorld(Word self) { return call<s32>(0x4DE610, self); }
inline s32 SceneDatabase_RegisterEntityClasses() { return call<s32>(0x4F2800, 0); }
inline s32 FrontEndFrame_SelectLayoutSet(Word self, Word a1, Word a2) { return call<s32>(0x518250, self, {a1, a2}); }
inline s32 LoadingScreen_End() { return call<s32>(0x57C250, 0); }
inline s32 LoadingScreen_Begin(Word self) { return call<s32>(0x57CB60, self); }
inline s32 function_57D0C0() { return call<s32>(0x57D0C0, 0); }
inline s32 MenuRecords_FindForEntryKind(Word self) { return callVia<s32>(k3_005D7070, 0x5D7070, self); }
inline void Game_SyncLobbySettingsFromLua() { call(0x5E2F00, 0); }
inline s32 MissionStats_ResetForMission(Word self) { return callVia<s32>(k3_00626930, 0x626930, self); }
inline void InGameHudRoot_ForceSelectUnit(Word self) { callVia<u32>(k3_006485A0, 0x6485A0, self); }
inline s32 FrontEndManager_DeactivateAndHideScreens(Word self) { return call<s32>(0x6878F0, self); }
inline InGameInterface* InGameInterface_Construct(Word self) { return call<InGameInterface*>(0x68A990, self); }
inline s32 Game_ClearMissionLuaGlobals() { return call<s32>(0x6AD600, 0); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 MarkerClasses_ResetLuaTable() { return callVia<s32>(k3_006D74B0, 0x6D74B0, 0); }
inline s32 BulletClasses_ReloadFromLua() { return callVia<s32>(k3_006E9C50, 0x6E9C50, 0); }
inline s32 MessageManager_LoadMessages(Word self, Word a1) { return callVia<s32>(k3_007065E0, 0x7065E0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_PurgeNetEntityMessages(Word self) { return callVia<s32>(k3_0076DA60, 0x76DA60, self); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, 0x770AF0, self, {a1}); }
inline s32 Replication_DrainChildQueues() { return callVia<s32>(k3_0077F5E0, 0x77F5E0, 0); }
inline bool Profile_OwnsContentId(Word self, Word a1) { return callVia<bool>(k3_007F8890, 0x7F8890, self, {a1}); }
inline s32 NoseArt_LoadTextures(Word self) { return callVia<s32>(k3_007FA2D0, 0x7FA2D0, self); }
inline u32 Recon_EnsureSlot(Word self) { return call<u32>(0x8053C0, self); }
inline s32 Recon_RebuildSlotLists(Word self) { return call<s32>(0x8073C0, self); }
inline s32 Recon_ForceRefreshNow() { return callVia<s32>(k3_00807A50, 0x807A50, 0); }
inline s32 Stationary_ResetLuaClassTable() { return callVia<s32>(k3_0084EB60, 0x84EB60, 0); }
inline s32 Effects_ClearLuaTable() { return callVia<s32>(k3_00869D20, 0x869D20, 0); }
inline s32 MissionClock_ResetState(Word a1) { return callVia<s32>(k3_00874640, 0x874640, 0, {a1}); }
inline void MissionScript_RunFile(Word self, Word a1) { callVia<u32>(k3_008860B0, 0x8860B0, self, {a1}); }
inline s32 GameSettings_GetLanguageName(Word self) { return callVia<s32>(k3_008D4870, 0x8D4870, self); }
inline void GameSettings_SelectLanguageByName(Word self, Word a1) { callVia<u32>(k3_008D56C0, 0x8D56C0, self, {a1}); }
inline s32 GameSettings_CollectLanguageNames(Word a1) { return callVia<s32>(k3_008D76C0, 0x8D76C0, 0, {a1}); }
inline s32 split_command_line(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0094EC70, 0x94EC70, self, edx_, {a1}); }
inline s32 EntityIdTable_Reset(Word self) { return callVia<s32>(k3_00951560, 0x951560, self); }
inline s32 VehicleClass_MarkPartyRequired(Word self, Word edx_) { return callRegistersVia<s32>(k3_0095BA60, 0x95BA60, self, edx_); }
inline s32 VehicleClassRegistry_ClearLuaClassTables() { return callVia<s32>(k3_0095CA70, 0x95CA70, 0); }
}
}
