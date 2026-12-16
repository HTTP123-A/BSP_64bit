// xmission4293f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission4293f0_types.h"

namespace game::xmission4293f0 {
constexpr u32 kImport_xlive_5292 = 0xCE267C;   // import
constexpr u32 kTable_MetricStringData = 0xD01290;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_Effects_before_mainmenu = 0xCE8298;   // "Effects before mainmenu"
constexpr u32 kText_GA_HM = 0xCE824C;   // "GA_HM"
constexpr u32 kText_GILoading_SLM_LOAD_FRONTEND = 0xCE8254;   // "GILoading::SLM_LOAD_FRONTEND"
constexpr u32 kText_GILoading_SLM_LOAD_FRONTEND_RETURN = 0xCE8274;   // "GILoading::SLM_LOAD_FRONTEND_RETURN"
constexpr u32 kText_Sounds_before_mainmenu = 0xCE82B0;   // "Sounds before mainmenu"
constexpr u32 kText_Textures_before_mainmenu = 0xCE82C8;   // "Textures before mainmenu"
constexpr u32 kText_collectgarbage_collect = 0xCE4DE0;   // "collectgarbage("collect")"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<FrontEndManager>& g_E198AC = global<Ref<FrontEndManager>>(0xE198AC);
inline Ref<Object_31>& g_E198B4 = global<Ref<Object_31>>(0xE198B4);
inline Ref<Object_29>& g_E198B8 = global<Ref<Object_29>>(0xE198B8);
inline Ref<Object_27>& g_E198C8 = global<Ref<Object_27>>(0xE198C8);
inline Ref<AwardRegistry>& g_E19900 = global<Ref<AwardRegistry>>(0xE19900);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<Object_26>& g_F8D394 = global<Ref<Object_26>>(0xF8D394);
inline double& g_109DB48 = global<double>(0x109DB48);
namespace exe {
inline bool XenonSystemManager_IsLiveEnabledAccount(Word self) { return callVia<bool>(k3_00A3E520, 0xA3E520, self); }
inline s32 OnlineAwards_GrantIfSessionActive(Word self, Word a1) { return callVia<s32>(k3_00A410A0, 0xA410A0, self, {a1}); }
inline MetricStringData* function_A51E50(Word a1) { return call<MetricStringData*>(0xA51E50, 0, {a1}); }
inline s32 function_A529D0(Word self, Word a1) { return call<s32>(0xA529D0, self, {a1}); }
inline bool function_A53210(Word self) { return call<bool>(0xA53210, self); }
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, 0xA7A460, 0, {a1}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, 0xBDCB30, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, 0xBE0A30, self, {a1, a2}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool BitCursor_ReadBits(Word self, Word a1, Word a2) { return callVia<bool>(k3_00428BB0, 0x428BB0, self, {a1, a2}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, 0x428F50, self, {a1, a2}); }
inline s32 NativeString_ConstructCopy(Word self, Word edx_) { return callRegistersVia<s32>(k3_0044BCB0, 0x44BCB0, self, edx_); }
inline s32 EngineMovie_UpdateTracks(Word self) { return callVia<s32>(k3_0045C560, 0x45C560, self); }
inline s32 EngineMovie_Stop(Word self, Word ebx_) { return callWith<s32>(0x45F600, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline bool XenonSystemManager_IsSignedIntoLive(Word self) { return callVia<bool>(k3_004B44F0, 0x4B44F0, self); }
inline s32 Game_RaiseMultiplayerMenu(Word self) { return callVia<s32>(k3_004BFC70, 0x4BFC70, self); }
inline s32 GameplayEffectManager_GetSingleton(Word self) { return call<s32>(0x4C1650, self); }
inline Object_34* function_4C8B80(Word self, Word a1, Word a2) { return callVia<Object_34*>(k3_004C8B80, 0x4C8B80, self, {a1, a2}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 Game_ClearPendingMissionName(Word self, Word ebx_) { return callWith<s32>(0x4D2A80, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Game_PollPlatformSessionEvents(Word self) { return call<s32>(0x4DB290, self); }
inline s32 Game_OnInit(Word self) { return call<s32>(0x4E3AA0, self); }
inline s32 LoadingScreen_ReportProgress(Word a1) { return callVia<s32>(k3_0057BEC0, 0x57BEC0, 0, {a1}); }
inline s32 LoadingScreen_End() { return call<s32>(0x57C250, 0); }
inline s32 LoadingScreen_Begin(Word self) { return call<s32>(0x57CB60, self); }
inline s32 LoadingScreen_PublishConfig(Word self) { return call<s32>(0x57CFF0, self); }
inline LoadingScreen* LoadingScreen_BuildDefaultConfig(Word self) { return callVia<LoadingScreen*>(k3_0057D0D0, 0x57D0D0, self); }
inline s32 MainMenu_StartTitleMusic(Word ebx_) { return callWith<s32>(0x5884A0, {{&Cpu::ebx, ebx_}}, {}); }
inline bool Game_AcceptPendingInvite(Word ebx_) { return callWith<bool>(0x67D6E0, {{&Cpu::ebx, ebx_}}, {}); }
inline FrontEndManager* MainMenu_Construct(Word self) { return call<FrontEndManager*>(0x686170, self); }
inline Object_31* MultiMenu_Construct(Word self) { return callVia<Object_31*>(k3_006887E0, 0x6887E0, self); }
inline Object_29* OptionsMenu_Construct(Word self) { return call<Object_29*>(0x689800, self); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 AwardRegistry_GetAchievementId(Word self, Word a1) { return callVia<s32>(k3_006B8DA0, 0x6B8DA0, self, {a1}); }
inline s32 STL_allocator_allocate(Word self) { return call<s32>(0x750F90, self); }
inline MetricStringData* MetricStringData_Construct(Word self, Word a1) { return call<MetricStringData*>(0x751800, self, {a1}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x752360, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_inst_752900(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x752900, self, edx_, {a1, a2}); }
inline s32 STL_xlen_throw() { return call<s32>(0x754260, 0); }
inline s32 STL_inst_754380(Word self, Word a1) { return call<s32>(0x754380, self, {a1}); }
inline Object_17* STL_inst_755320(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_17*>(0x755320, self, {a1, a2, a3, a4}); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(0x76FAD0, self, {a1}); }
inline s32 AwardTracker_RecordAtLeast(Word self, Word a1, Word a2) { return callVia<s32>(k3_007FBE20, 0x7FBE20, self, {a1, a2}); }
inline s32 STL_IntPointerTree18_IncrementCheckedIterator(Word self) { return call<s32>(0x869A20, self); }
inline s32 STL_inst_86B0B0(Word self, Word a1) { return call<s32>(0x86B0B0, self, {a1}); }
inline bool LegacySave_MidwayFolderPreexisted(Word ebx_) { return callWith<bool>(0x90C5D0, {{&Cpu::ebx, ebx_}}, {}); }
}
}
