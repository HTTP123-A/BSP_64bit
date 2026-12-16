#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4da780_types.h"

namespace game::h4da780 {
constexpr u32 kText_After_scene_term = 0xCE7B1C;   // "After scene term"
constexpr u32 kText_PostScnTermModels = 0xCE7ACC;   // "PostScnTermModels"
constexpr u32 kText_PostScnTermShaders = 0xCE7AE0;   // "PostScnTermShaders "
constexpr u32 kText_PostScnTermSounds = 0xCE7AF4;   // "PostScnTermSounds"
constexpr u32 kText_PostScnTermTextures = 0xCE7B08;   // "PostScnTermTextures"
constexpr u32 kText_collectgarbage_collect = 0xCE4DE0;   // "collectgarbage("collect")"
constexpr u32 kText_new_cameramover_setted_d = 0xCE78C4;   // " new cameramover setted! %d"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(0xE18680);
inline Ref<Object_32>& g_E188B4 = global<Ref<Object_32>>(0xE188B4);
inline u8& g_E188BD = global<u8>(0xE188BD);
inline Ref<Object_28>& g_E18A64 = global<Ref<Object_28>>(0xE18A64);
inline s32& g_E18A68 = global<s32>(0xE18A68);
inline Ref<Object_29>& g_E18A70 = global<Ref<Object_29>>(0xE18A70);
inline s32& g_E18A74 = global<s32>(0xE18A74);
inline Ref<Object_23>& g_E18A78 = global<Ref<Object_23>>(0xE18A78);
inline Ref<MainMenuCommandOwner>& g_E1930C = global<Ref<MainMenuCommandOwner>>(0xE1930C);
inline u8& g_E19894 = global<u8>(0xE19894);
inline Ref<Object_19>& g_E198C4 = global<Ref<Object_19>>(0xE198C4);
inline u8& g_F874FD = global<u8>(0xF874FD);
inline Ref<StreamedDialogManager>& g_F8BBCC = global<Ref<StreamedDialogManager>>(0xF8BBCC);
inline s32& g_F8BBD8 = global<s32>(0xF8BBD8);
inline Ref<InputDeviceTable>& g_F8BBF4 = global<Ref<InputDeviceTable>>(0xF8BBF4);
inline Ref<Object_37>& g_F8D394 = global<Ref<Object_37>>(0xF8D394);
namespace exe {
inline s32 StreamedDialogManager_SetTargetLevel(Word self, Word a1) { return callVia<s32>(k3_00A77860, 0xA77860, self, {a1}); }
inline s32 StreamedDialogManager_ClearChannels(Word self) { return callVia<s32>(k3_00A77C10, 0xA77C10, self); }
inline s32 SoundManager_ApplyGlobalLevel(Word self, Word a1) { return callVia<s32>(k3_00A7A440, 0xA7A440, self, {a1}); }
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, 0xA7A460, 0, {a1}); }
inline s32 InputDeviceTable_ResetSlots(Word self) { return callVia<s32>(k3_00A900F0, 0xA900F0, self); }
inline s32 InputManager_GetContextLevel(Word self, Word a1) { return call<s32>(0xA92290, self, {a1}); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return call<s32>(0xA933F0, self, {a1, a2}); }
inline s32 GamepadForce_ClearAllChannels() { return callVia<s32>(k3_00A95CB0, 0xA95CB0, 0); }
inline s32 GuiAnimatedValue_Restart(Word self, Word a1) { return call<s32>(0xAA0E20, self, {a1}); }
inline s32 GuiManager_SetPointerVisible(Word self, Word a1) { return call<s32>(0xAA0E50, self, {a1}); }
inline s32 function_AA0F30() { return call<s32>(0xAA0F30, 0); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 ResourceManager_DumpCsv(Word self, Word a1, Word a2) { return call<s32>(0xB811C0, self, {a1, a2}); }
inline s32 AllocationStats_LogStartupReport(Word a1) { return call<s32>(0xBE3FD0, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Dyn_World_FlushPendingBodyRemovals(Word self, Word edi_) { return callWith<s32>(0xC4D980, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 AvoidZoneManager_ClearGroups(Word self) { return callVia<s32>(k3_0041F600, 0x41F600, self); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return call<AvoidZoneManager*>(0x4218E0, self); }
inline s32 function_4254B0(Word a1, Word a2) { return call<s32>(0x4254B0, 0, {a1, a2}); }
inline s32 GameDynamicsList_ReleaseAll(Word self) { return callVia<s32>(k3_00447060, 0x447060, self); }
inline s32 CutscenePlayer_Destruct(Word self) { return callVia<s32>(k3_0045D930, 0x45D930, self); }
inline s32 EngineMovie_Stop(Word self, Word ebx_) { return callWith<s32>(0x45F600, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SceneDatabase_ReleaseRecordsAndPending(Word self) { return callVia<s32>(k3_0046BD10, 0x46BD10, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline s32 ParentList_ClearRawHeaderStorage(Word self) { return call<s32>(0x4BF8E0, self); }
inline s32 Game_ReleaseSessionRenderResources(Word self) { return callVia<s32>(k3_004BFD70, 0x4BFD70, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline ResourceManager* ResourceManager_GetSingleton(Word self) { return call<ResourceManager*>(0x4C1400, self); }
inline s32 STL_IntOnlyTree_DestroySubtree_N14(Word self, Word a1) { return call<s32>(0x4C1890, self, {a1}); }
inline s32 function_4C1FF0(Word self, Word a1) { return call<s32>(0x4C1FF0, self, {a1}); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, 0x4CD0F0, self, {a1, a2, a3}); }
inline s32 NativeStringSet_EraseSubtree(Word self, Word a1) { return call<s32>(0x4CEC60, self, {a1}); }
inline s32 STL_GameStringPayloadTree_DestroySubtree_N28(Word self, Word a1) { return call<s32>(0x4D16C0, self, {a1}); }
inline s32 function_4D17C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004D17C0, 0x4D17C0, self, {a1, a2, a3, a4, a5}); }
inline s32 Game_DestroyWorld(Word self) { return call<s32>(0x4D2BB0, self); }
inline s32 Game_NilScriptAddedGlobals(Word self) { return call<s32>(0x4D32A0, self); }
inline s32 GameInputContexts_PushLevel(Word a1, Word a2) { return call<s32>(0x4D8A50, 0, {a1, a2}); }
inline s32 GameInputContexts_PushLevel_4D8AE0(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D8AE0, 0x4D8AE0, 0, {a1, a2, a3, a4}); }
inline s32 GameInputContexts_PushLevel_4D8B70(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D8B70, 0x4D8B70, 0, {a1, a2, a3, a4}); }
inline s32 GameInputContexts_SetLevel4Set(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D8C00, 0x4D8C00, 0, {a1, a2, a3, a4}); }
inline s32 FrontEndScreens_SetLevel1Set(Word a1, Word a2, Word a3) { return call<s32>(0x4F8530, 0, {a1, a2, a3}); }
inline s32 FrontEndScreens_SetLevel2Set(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F85D0, 0x4F85D0, 0, {a1, a2, a3}); }
inline s32 FrontEndScreens_SetLevel3Set(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F8670, 0x4F8670, 0, {a1, a2, a3}); }
inline s32 FrontEndScreens_SetLevel4Set(Word a1, Word a2, Word a3) { return call<s32>(0x4F8710, 0, {a1, a2, a3}); }
inline s32 MainMenuCommandOwner_SetHelpVariant(Word self, Word a1) { return call<s32>(0x549620, self, {a1}); }
inline s32 Observer_PurgeLocked() { return callVia<s32>(k3_00695E40, 0x695E40, 0); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 MarkerClasses_Clear() { return callVia<s32>(k3_006DB2F0, 0x6DB2F0, 0); }
inline s32 Session_PurgeNetEntityMessages(Word self) { return callVia<s32>(k3_0076DA60, 0x76DA60, self); }
inline s32 Recon_DestroyAllSlots() { return callVia<s32>(k3_008034E0, 0x8034E0, 0); }
inline s32 MissionClock_ResetState(Word a1) { return callVia<s32>(k3_00874640, 0x874640, 0, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
