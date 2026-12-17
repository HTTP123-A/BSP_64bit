// xmission4293f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission4293f0_types.h"

namespace game::xmission4293f0 {
constexpr u32 kImport_xlive_5292 = game::exe::var::import::xlive_ordinal_5292;   // import
constexpr u32 kTable_MetricStringData = game::exe::var::rdata::rdata_D01290;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_Effects_before_mainmenu = game::exe::var::text::Effects_before_mainmenu;   // "Effects before mainmenu"
constexpr u32 kText_GA_HM = game::exe::var::text::GA_HM;   // "GA_HM"
constexpr u32 kText_GILoading_SLM_LOAD_FRONTEND = game::exe::var::text::GILoading_SLM_LOAD_FRONTEND;   // "GILoading::SLM_LOAD_FRONTEND"
constexpr u32 kText_GILoading_SLM_LOAD_FRONTEND_RETURN = game::exe::var::text::GILoading_SLM_LOAD_FRONTEND_RETURN;   // "GILoading::SLM_LOAD_FRONTEND_RETURN"
constexpr u32 kText_Sounds_before_mainmenu = game::exe::var::text::Sounds_before_mainmenu;   // "Sounds before mainmenu"
constexpr u32 kText_Textures_before_mainmenu = game::exe::var::text::Textures_before_mainmenu;   // "Textures before mainmenu"
constexpr u32 kText_collectgarbage_collect = game::exe::var::text::collectgarbage_collect;   // "collectgarbage("collect")"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<FrontEndManager>& g_E198AC = global<Ref<FrontEndManager>>(game::exe::var::menus::main);
inline Ref<Object_31>& g_E198B4 = global<Ref<Object_31>>(game::exe::var::menus::network);
inline Ref<Object_29>& g_E198B8 = global<Ref<Object_29>>(game::exe::var::menus::options);
inline Ref<Object_27>& g_E198C8 = global<Ref<Object_27>>(game::exe::var::menu::title);
inline Ref<AwardRegistry>& g_E19900 = global<Ref<AwardRegistry>>(game::exe::var::mission::awards);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<Object_26>& g_F8D394 = global<Ref<Object_26>>(game::exe::var::mission::renderer);
inline double& g_109DB48 = global<double>(game::exe::var::data::data_109DB48);
namespace exe {
inline bool XenonSystemManager_IsLiveEnabledAccount(Word self) { return callVia<bool>(k3_00A3E520, game::exe::fn::other::BSP_XenonSystemManager_IsLiveEnabledAccount, self); }
inline s32 OnlineAwards_GrantIfSessionActive(Word self, Word a1) { return callVia<s32>(k3_00A410A0, game::exe::fn::network::BSP_OnlineAwards_GrantIfSessionActive, self, {a1}); }
inline MetricStringData* function_A51E50(Word a1) { return call<MetricStringData*>(game::exe::fn::other::fn_A51E50, 0, {a1}); }
inline s32 function_A529D0(Word self, Word a1) { return call<s32>(game::exe::fn::other::fn_A529D0, self, {a1}); }
inline bool function_A53210(Word self) { return call<bool>(game::exe::fn::other::fn_A53210, self); }
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, 0, {a1}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, game::exe::fn::other::BSP_FileBlock_Destroy, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, game::exe::fn::other::BSP_FileBlock_Construct, self, {a1, a2}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool BitCursor_ReadBits(Word self, Word a1, Word a2) { return callVia<bool>(k3_00428BB0, game::exe::fn::other::BSP_BitCursor_ReadBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, game::exe::fn::other::BSP_BitCursor_WriteBits, self, {a1, a2}); }
inline s32 NativeString_ConstructCopy(Word self, Word edx_) { return callRegistersVia<s32>(k3_0044BCB0, game::exe::fn::other::BSP_NativeString_ConstructCopy, self, edx_); }
inline s32 EngineMovie_UpdateTracks(Word self) { return callVia<s32>(k3_0045C560, game::exe::fn::planes::BSP_EngineMovie_UpdateTracks, self); }
inline s32 EngineMovie_Stop(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::planes::BSP_EngineMovie_Stop, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline bool XenonSystemManager_IsSignedIntoLive(Word self) { return callVia<bool>(k3_004B44F0, game::exe::fn::other::BSP_XenonSystemManager_IsSignedIntoLive, self); }
inline s32 Game_RaiseMultiplayerMenu(Word self) { return callVia<s32>(k3_004BFC70, game::exe::fn::hud::BSP_Game_RaiseMultiplayerMenu, self); }
inline s32 GameplayEffectManager_GetSingleton(Word self) { return callVia<s32>(k3_004C1650, game::exe::fn::effects::effectKinds, self); }
inline Object_34* function_4C8B80(Word self, Word a1, Word a2) { return callVia<Object_34*>(k3_004C8B80, game::exe::fn::shared::fn_4C8B80, self, {a1, a2}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 Game_ClearPendingMissionName(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::script::BSP_Game_ClearPendingMissionName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Game_PollPlatformSessionEvents(Word self) { return callVia<s32>(k3_004DB290, game::exe::fn::network::BSP_Game_PollPlatformSessionEvents, self); }
inline s32 Game_OnInit(Word self) { return callVia<s32>(k3_004E3AA0, game::exe::fn::app::BSP_Game_OnInit, self); }
inline s32 LoadingScreen_ReportProgress(Word a1) { return callVia<s32>(k3_0057BEC0, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, 0, {a1}); }
inline s32 LoadingScreen_End() { return callVia<s32>(k3_0057C250, game::exe::fn::other::BSP_LoadingScreen_End, 0); }
inline s32 LoadingScreen_Begin(Word self) { return callVia<s32>(k3_0057CB60, game::exe::fn::other::BSP_LoadingScreen_Begin, self); }
inline s32 LoadingScreen_PublishConfig(Word self) { return callVia<s32>(k3_0057CFF0, game::exe::fn::loadingScreen::publishConfig, self); }
inline LoadingScreen* LoadingScreen_BuildDefaultConfig(Word self) { return callVia<LoadingScreen*>(k3_0057D0D0, game::exe::fn::other::BSP_LoadingScreen_BuildDefaultConfig, self); }
inline s32 MainMenu_StartTitleMusic(Word ebx_) { return callWith<s32>(game::exe::fn::mainMenu::startTitleMusic, {{&Cpu::ebx, ebx_}}, {}); }
inline bool Game_AcceptPendingInvite(Word ebx_) { return callWith<bool>(game::exe::fn::other::BSP_Game_AcceptPendingInvite, {{&Cpu::ebx, ebx_}}, {}); }
inline FrontEndManager* MainMenu_Construct(Word self) { return callVia<FrontEndManager*>(k3_00686170, game::exe::fn::hud::BSP_MainMenu_Construct, self); }
inline Object_31* MultiMenu_Construct(Word self) { return callVia<Object_31*>(k3_006887E0, game::exe::fn::hud::BSP_MultiMenu_Construct, self); }
inline Object_29* OptionsMenu_Construct(Word self) { return callVia<Object_29*>(k3_00689800, game::exe::fn::hud::BSP_OptionsMenu_Construct, self); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline s32 AwardRegistry_GetAchievementId(Word self, Word a1) { return callVia<s32>(k3_006B8DA0, game::exe::fn::other::BSP_AwardRegistry_GetAchievementId, self, {a1}); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_00750F90, game::exe::fn::other::STL_allocator_allocate_00750f90, self); }
inline MetricStringData* MetricStringData_Construct(Word self, Word a1) { return callVia<MetricStringData*>(k3_00751800, game::exe::fn::other::BSP_MetricStringData_Construct, self, {a1}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00752360, game::exe::fn::other::STL_inst_00752360, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_inst_752900(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::other::STL_inst_00752900, self, edx_, {a1, a2}); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00754260, game::exe::fn::other::STL_xlen_throw_00754260, 0); }
inline s32 STL_inst_754380(Word self, Word a1) { return callVia<s32>(k3_00754380, game::exe::fn::other::STL_inst_00754380, self, {a1}); }
inline Object_17* STL_inst_755320(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_17*>(k3_00755320, game::exe::fn::other::STL_inst_00755320, self, {a1, a2, a3, a4}); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
inline s32 AwardTracker_RecordAtLeast(Word self, Word a1, Word a2) { return callVia<s32>(k3_007FBE20, game::exe::fn::other::BSP_AwardTracker_RecordAtLeast, self, {a1, a2}); }
inline s32 STL_IntPointerTree18_IncrementCheckedIterator(Word self) { return callVia<s32>(k3_00869A20, game::exe::fn::other::STL_IntPointerTree18_IncrementCheckedIterator, self); }
inline s32 STL_inst_86B0B0(Word self, Word a1) { return callVia<s32>(k3_0086B0B0, game::exe::fn::other::STL_inst_0086b0b0, self, {a1}); }
inline bool LegacySave_MidwayFolderPreexisted(Word ebx_) { return callWith<bool>(game::exe::fn::other::BSP_LegacySave_MidwayFolderPreexisted, {{&Cpu::ebx, ebx_}}, {}); }
}
}
