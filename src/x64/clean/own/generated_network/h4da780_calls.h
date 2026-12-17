#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4da780_types.h"

namespace game::h4da780 {
constexpr u32 kText_After_scene_term = game::exe::var::text::After_scene_term;   // "After scene term"
constexpr u32 kText_PostScnTermModels = game::exe::var::text::PostScnTermModels;   // "PostScnTermModels"
constexpr u32 kText_PostScnTermShaders = game::exe::var::text::PostScnTermShaders;   // "PostScnTermShaders "
constexpr u32 kText_PostScnTermSounds = game::exe::var::text::PostScnTermSounds;   // "PostScnTermSounds"
constexpr u32 kText_PostScnTermTextures = game::exe::var::text::PostScnTermTextures;   // "PostScnTermTextures"
constexpr u32 kText_collectgarbage_collect = game::exe::var::text::collectgarbage_collect;   // "collectgarbage("collect")"
constexpr u32 kText_new_cameramover_setted_d = game::exe::var::text::new_cameramover_setted_d;   // " new cameramover setted! %d"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(game::exe::var::mission::unitStock);
inline Ref<Object_32>& g_E188B4 = global<Ref<Object_32>>(game::exe::var::scene::newestPool);
inline u8& g_E188BD = global<u8>(game::exe::var::data::data_E188BD);
inline Ref<Object_28>& g_E18A64 = global<Ref<Object_28>>(game::exe::var::data::data_E18A64);
inline s32& g_E18A68 = global<s32>(game::exe::var::data::data_E18A68);
inline Ref<Object_29>& g_E18A70 = global<Ref<Object_29>>(game::exe::var::data::data_E18A70);
inline s32& g_E18A74 = global<s32>(game::exe::var::data::data_E18A74);
inline Ref<Object_23>& g_E18A78 = global<Ref<Object_23>>(game::exe::var::data::data_E18A78);
inline Ref<MainMenuCommandOwner>& g_E1930C = global<Ref<MainMenuCommandOwner>>(game::exe::var::helpBar);
inline u8& g_E19894 = global<u8>(game::exe::var::data::locked);
inline Ref<Object_19>& g_E198C4 = global<Ref<Object_19>>(game::exe::var::view);
inline u8& g_F874FD = global<u8>(game::exe::var::anyHoming);
inline Ref<StreamedDialogManager>& g_F8BBCC = global<Ref<StreamedDialogManager>>(game::exe::var::mission::dialogs);
inline s32& g_F8BBD8 = global<s32>(game::exe::var::mission::sounds);
inline Ref<InputDeviceTable>& g_F8BBF4 = global<Ref<InputDeviceTable>>(game::exe::var::inputDevices);
inline Ref<Object_37>& g_F8D394 = global<Ref<Object_37>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 StreamedDialogManager_SetTargetLevel(Word self, Word a1) { return callVia<s32>(k3_00A77860, game::exe::fn::ai::BSP_StreamedDialogManager_SetTargetLevel, self, {a1}); }
inline s32 StreamedDialogManager_ClearChannels(Word self) { return callVia<s32>(k3_00A77C10, game::exe::fn::files::BSP_StreamedDialogManager_ClearChannels, self); }
inline s32 SoundManager_ApplyGlobalLevel(Word self, Word a1) { return callVia<s32>(k3_00A7A440, game::exe::fn::mission::setLoudness, self, {a1}); }
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, 0, {a1}); }
inline s32 InputDeviceTable_ResetSlots(Word self) { return callVia<s32>(k3_00A900F0, game::exe::fn::camera::BSP_InputDeviceTable_ResetSlots, self); }
inline s32 InputManager_GetContextLevel(Word self, Word a1) { return callVia<s32>(k3_00A92290, game::exe::fn::camera::BSP_InputManager_GetContextLevel, self, {a1}); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A933F0, game::exe::fn::input::setContext, self, {a1, a2}); }
inline s32 GamepadForce_ClearAllChannels() { return callVia<s32>(k3_00A95CB0, game::exe::fn::camera::BSP_GamepadForce_ClearAllChannels, 0); }
inline s32 GuiAnimatedValue_Restart(Word self, Word a1) { return callVia<s32>(k3_00AA0E20, game::exe::fn::models::BSP_GuiAnimatedValue_Restart, self, {a1}); }
inline s32 GuiManager_SetPointerVisible(Word self, Word a1) { return callVia<s32>(k3_00AA0E50, game::exe::fn::hud::BSP_GuiManager_SetPointerVisible, self, {a1}); }
inline s32 function_AA0F30() { return callVia<s32>(k3_00AA0F30, game::exe::fn::network::fn_AA0F30, 0); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 ResourceManager_DumpCsv(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B811C0, game::exe::fn::files::BSP_ResourceManager_DumpCsv, self, {a1, a2}); }
inline s32 AllocationStats_LogStartupReport(Word a1) { return callVia<s32>(k3_00BE3FD0, game::exe::fn::other::BSP_AllocationStats_LogStartupReport, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Dyn_World_FlushPendingBodyRemovals(Word self, Word edi_) { return callWith<s32>(game::exe::fn::other::Dyn_World_FlushPendingBodyRemovals, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 AvoidZoneManager_ClearGroups(Word self) { return callVia<s32>(k3_0041F600, game::exe::fn::ai::BSP_AvoidZoneManager_ClearGroups, self); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return callVia<AvoidZoneManager*>(k3_004218E0, game::exe::fn::zones::all, self); }
inline s32 function_4254B0(Word a1, Word a2) { return call<s32>(game::exe::fn::planes::complain, 0, {a1, a2}); }
inline s32 GameDynamicsList_ReleaseAll(Word self) { return callVia<s32>(k3_00447060, game::exe::fn::mission::releaseDynamics, self); }
inline s32 CutscenePlayer_Destruct(Word self) { return callVia<s32>(k3_0045D930, game::exe::fn::other::BSP_CutscenePlayer_Destruct, self); }
inline s32 EngineMovie_Stop(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::planes::BSP_EngineMovie_Stop, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SceneDatabase_ReleaseRecordsAndPending(Word self) { return callVia<s32>(k3_0046BD10, game::exe::fn::other::BSP_SceneDatabase_ReleaseRecordsAndPending, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 ParentList_ClearRawHeaderStorage(Word self) { return callVia<s32>(k3_004BF8E0, game::exe::fn::mission::clearUnitLinks, self); }
inline s32 Game_ReleaseSessionRenderResources(Word self) { return callVia<s32>(k3_004BFD70, game::exe::fn::render::BSP_Game_ReleaseSessionRenderResources, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline ResourceManager* ResourceManager_GetSingleton(Word self) { return callVia<ResourceManager*>(k3_004C1400, game::exe::fn::effects::resources, self); }
inline s32 STL_IntOnlyTree_DestroySubtree_N14(Word self, Word a1) { return callVia<s32>(k3_004C1890, game::exe::fn::other::STL_IntOnlyTree_DestroySubtree_N14_004C1890, self, {a1}); }
inline s32 function_4C1FF0(Word self, Word a1) { return callVia<s32>(k3_004C1FF0, game::exe::fn::other::fn_4C1FF0, self, {a1}); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, game::exe::fn::session::setCinematic, self, {a1, a2, a3}); }
inline s32 NativeStringSet_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_004CEC60, game::exe::fn::other::BSP_NativeStringSet_EraseSubtree, self, {a1}); }
inline s32 STL_GameStringPayloadTree_DestroySubtree_N28(Word self, Word a1) { return callVia<s32>(k3_004D16C0, game::exe::fn::weapons::STL_GameStringPayloadTree_DestroySubtree_N28, self, {a1}); }
inline s32 function_4D17C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004D17C0, game::exe::fn::network::fn_4D17C0, self, {a1, a2, a3, a4, a5}); }
inline s32 Game_DestroyWorld(Word self) { return callVia<s32>(k3_004D2BB0, game::exe::fn::other::BSP_Game_DestroyWorld, self); }
inline s32 Game_NilScriptAddedGlobals(Word self) { return callVia<s32>(k3_004D32A0, game::exe::fn::script::BSP_Game_NilScriptAddedGlobals, self); }
inline s32 GameInputContexts_PushLevel(Word a1, Word a2) { return callVia<s32>(k3_004D8A50, game::exe::fn::camera::BSP_GameInputContexts_PushLevel_004d8a50, 0, {a1, a2}); }
inline s32 GameInputContexts_PushLevel_4D8AE0(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D8AE0, game::exe::fn::screens::closeList, 0, {a1, a2, a3, a4}); }
inline s32 GameInputContexts_PushLevel_4D8B70(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D8B70, game::exe::fn::screens::openList, 0, {a1, a2, a3, a4}); }
inline s32 GameInputContexts_SetLevel4Set(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D8C00, game::exe::fn::menu::inputLevel4, 0, {a1, a2, a3, a4}); }
inline s32 FrontEndScreens_SetLevel1Set(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F8530, game::exe::fn::other::BSP_FrontEndScreens_SetLevel1Set, 0, {a1, a2, a3}); }
inline s32 FrontEndScreens_SetLevel2Set(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F85D0, game::exe::fn::frontEndScreens::setLevel2Set, 0, {a1, a2, a3}); }
inline s32 FrontEndScreens_SetLevel3Set(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F8670, game::exe::fn::screens::showOnLevel3, 0, {a1, a2, a3}); }
inline s32 FrontEndScreens_SetLevel4Set(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F8710, game::exe::fn::menu::level4, 0, {a1, a2, a3}); }
inline s32 MainMenuCommandOwner_SetHelpVariant(Word self, Word a1) { return callVia<s32>(k3_00549620, game::exe::fn::hud::BSP_MainMenuCommandOwner_SetHelpVariant, self, {a1}); }
inline s32 Observer_PurgeLocked() { return callVia<s32>(k3_00695E40, game::exe::fn::other::BSP_Observer_PurgeLocked_00695e40, 0); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline s32 MarkerClasses_Clear() { return callVia<s32>(k3_006DB2F0, game::exe::fn::other::BSP_MarkerClasses_Clear, 0); }
inline s32 Session_PurgeNetEntityMessages(Word self) { return callVia<s32>(k3_0076DA60, game::exe::fn::network::BSP_Session_PurgeNetEntityMessages, self); }
inline s32 Recon_DestroyAllSlots() { return callVia<s32>(k3_008034E0, game::exe::fn::other::BSP_Recon_DestroyAllSlots, 0); }
inline s32 MissionClock_ResetState(Word a1) { return callVia<s32>(k3_00874640, game::exe::fn::script::BSP_MissionClock_ResetState, 0, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
