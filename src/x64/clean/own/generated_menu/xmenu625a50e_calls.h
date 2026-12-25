// xmenu625a50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu625a50e_types.h"

namespace game::xmenu625a50e {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_BriefingScreen_ = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_HudSceneInitScreen = game::exe::vtable::HudSceneInitScreen;   // table of functions
constexpr u32 kTable_HudSceneInitScreen_ = game::exe::vtable::HudSceneInitObserver;   // table of functions
constexpr u32 kTable_RewardsScreen = game::exe::var::rdata::rdata_CF50CC;   // table of functions
constexpr u32 kTable_RewardsScreen_ = game::exe::var::rdata::rdata_CF5098;   // table of functions
constexpr u32 kText_A_Text = game::exe::var::text::A_Text;   // "A_Text"
constexpr u32 kText_B_Text = game::exe::var::text::B_Text;   // "B_Text"
constexpr u32 kText_FE_pc_init_enter = game::exe::var::text::FE_pc_init_enter;   // "FE_pc.init_enter"
constexpr u32 kText_FE_pc_init_start = game::exe::var::text::FE_pc_init_start;   // "FE_pc.init_start"
constexpr u32 kText_FE_scoring_rank_text = game::exe::var::text::FE_scoring_rank_text;   // "FE.scoring_rank_text"
constexpr u32 kText_FE_scoring_unlock_text = game::exe::var::text::FE_scoring_unlock_text;   // "FE.scoring_unlock_text"
constexpr u32 kText_Pgb = game::exe::var::text::Pgb;   // "Pgb"
constexpr u32 kText_bg_Group = game::exe::var::text::bg_Group;   // "bg_Group"
constexpr u32 kText_frameFlag_Icon = game::exe::var::text::frameFlag_Icon;   // "frameFlag_Icon"
constexpr u32 kText_globals_continue = game::exe::var::text::globals_continue;   // "globals.continue"
constexpr u32 kText_hint_Text = game::exe::var::text::hint_Text;   // "hint_Text"
constexpr u32 kText_info_Text = game::exe::var::text::info_Text;   // "info_Text"
constexpr u32 kText_ingame_init_waitothers = game::exe::var::text::ingame_init_waitothers;   // "ingame.init_waitothers"
constexpr u32 kText_loadingLogo_FrameBox = game::exe::var::text::loadingLogo_FrameBox;   // "loadingLogo_FrameBox"
constexpr u32 kText_rank_Icon = game::exe::var::text::rank_Icon;   // "rank_Icon"
constexpr u32 kText_rank_Text = game::exe::var::text::rank_Text;   // "rank_Text"
constexpr u32 kText_title_Text = game::exe::var::text::title_Text;   // "title_Text"
constexpr u32 kText_unit_Icon = game::exe::var::text::unit_Icon;   // "unit_Icon"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline u32& g_E0877C = global<u32>(game::exe::var::menu::loadingHint);
inline s32& g_E08784 = global<s32>(game::exe::var::data::data_E08784);
inline s32& g_E08788 = global<s32>(game::exe::var::data::data_E08788);
inline u8& g_E08798 = global<u8>(game::exe::var::data::sideFrameFlag);
inline Ref<void>* const table_E08940 = &global<Ref<void>>(game::exe::var::data::data_E08940);
inline s32* const table_E08E00 = &global<s32>(game::exe::var::data::data_E08E00);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<FrontEndScreen>& g_E19698 = global<Ref<FrontEndScreen>>(game::exe::var::menu::pleaseWait);
inline Ref<Object_30>& g_E198AC = global<Ref<Object_30>>(game::exe::var::menus::main);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
inline Ref<Object_41>& g_F8A2FC = global<Ref<Object_41>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, self); return bothWords(); }
inline s32 function_A4D440(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D440, game::exe::fn::network::showGamerCard, 0, {a1, a2, a3}); }
inline s32 function_A4D470(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D470, game::exe::fn::menu::showFriendRequest, 0, {a1, a2, a3}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline Object_37* GuiWidget_GetSize(Word self) { return callVia<Object_37*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline u32 NativeString_Assign(Word self, Word a1) { return callVia<u32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool AutoTest_Step(Word self, Word a1) { return callVia<bool>(k3_00427190, game::exe::fn::autoTest::step, self, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return callVia<AutoTest*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline s32 IconAtlas_ApplyById(Word self, Word a1, Word a2) { return callVia<s32>(k3_004FB150, game::exe::fn::hud::BSP_IconAtlas_ApplyById, self, {a1, a2}); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return callVia<s32>(k3_004FBD20, game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator, self); }
inline u8 SessionFilter_ReadRankSetting(Word self) { return callVia<u8>(k3_00574050, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, self); }
inline u64 function_61D710(Word self) { callVia<u32>(k3_0061D710, game::exe::fn::menu::selectedXuid, self); return bothWords(); }
inline bool RewardsScreen_IsSelectedEntryFlagged(Word self) { return callVia<bool>(k3_0061D8B0, game::exe::fn::other::BSP_RewardsScreen_IsSelectedEntryFlagged, self); }
inline s32 RewardsScreen_ReleaseSoundHandles(Word self) { return callVia<s32>(k3_0061EC00, game::exe::fn::sound::BSP_RewardsScreen_ReleaseSoundHandles, self); }
inline s32 RewardsScoreRow_DestroyStrings(Word self) { return callVia<s32>(k3_0061F2C0, game::exe::fn::other::BSP_RewardsScoreRow_DestroyStrings, self); }
inline s32 ProfileBonusRecord_DestroyStrings(Word self) { return callVia<s32>(k3_0061F630, game::exe::fn::other::BSP_ProfileBonusRecord_DestroyStrings, self); }
inline s32 RewardsScreen_StepPage(Word self, Word a1) { return callVia<s32>(k3_00622E30, game::exe::fn::other::BSP_RewardsScreen_StepPage, self, {a1}); }
inline ProfileBonusRecord* STL_Copy_Record1C(Word a1, Word a2, Word a3) { return callVia<ProfileBonusRecord*>(k3_00623050, game::exe::fn::other::STL_Copy_Record1C_00623050, 0, {a1, a2, a3}); }
inline Object_6* function_6230B0(Word a1, Word a2, Word a3) { return callVia<Object_6*>(k3_006230B0, game::exe::fn::menu::fn_6230B0, 0, {a1, a2, a3}); }
inline s32 function_6243C0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006243C0, game::exe::fn::menu::fn_6243C0, self, edx_, {a1, a2}); }
inline s32 function_625980(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00625980, game::exe::fn::menu::fn_625980, self, {a1, a2, a3, a4, a5}); }
inline s32 function_625A00(Word self) { return callVia<s32>(k3_00625A00, game::exe::fn::menu::fn_625A00, self); }
inline Object_8* function_625E40(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_8*>(k3_00625E40, game::exe::fn::menu::fn_625E40, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00626040, game::exe::fn::other::STL_Vector_InsertN_00626040, self, {a1, a2, a3, a4}); }
inline s32 function_627820(Word self, Word a1) { return callVia<s32>(k3_00627820, game::exe::fn::other::fn_627820, self, {a1}); }
inline s32 function_6278D0(Word self, Word a1) { return callVia<s32>(k3_006278D0, game::exe::fn::other::fn_6278D0, self, {a1}); }
inline s32 RewardsScreen_Continue(Word self) { return callVia<s32>(k3_0062B110, game::exe::fn::other::BSP_RewardsScreen_Continue, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, self, {a1, a2, a3}); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, game::exe::fn::menu::constructScroller, self); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, game::exe::fn::hud::BSP_GuiScroller_BeginThumbDrag, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline bool ScoreTable_IsBadgeEarned(Word a1, Word a2) { return callVia<bool>(k3_0090C000, game::exe::fn::other::BSP_ScoreTable_IsBadgeEarned, 0, {a1, a2}); }
}
}
