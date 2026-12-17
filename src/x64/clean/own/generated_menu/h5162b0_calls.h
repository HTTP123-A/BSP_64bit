#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5162b0_types.h"

namespace game::h5162b0 {
constexpr u32 kText_globals_3dview = game::exe::var::text::globals_3dview;   // "globals.3dview"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_change = game::exe::var::text::globals_change;   // "globals.change"
constexpr u32 kText_globals_continue = game::exe::var::text::globals_continue;   // "globals.continue"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = game::exe::var::text::globals_scroll_menu;   // "globals.scroll_menu"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline Ref<MoviePlayer>& g_E18D48 = global<Ref<MoviePlayer>>(game::exe::var::moviePlayer);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline Ref<Object_11>& g_E198AC = global<Ref<Object_11>>(game::exe::var::menus::main);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
namespace exe {
inline s32 SoundStream_RequestFadeIn(Word self) { return callVia<s32>(k3_00A85C20, game::exe::fn::files::BSP_SoundStream_RequestFadeIn, self); }
inline s32 SoundStream_Start(Word self, Word a1) { return callVia<s32>(k3_00A867B0, game::exe::fn::files::BSP_SoundStream_Start, self, {a1}); }
inline GuiWidget* STL_inst(Word self, Word a1) { return callVia<GuiWidget*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline Object_24* function_A9CA00(Word self) { return callVia<Object_24*>(k3_00A9CA00, game::exe::fn::other::fn_A9CA00, self); }
inline GuiWidget* GuiManager_SelectHighlightWidget(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AA0F50, game::exe::fn::guiManager::selectHighlightWidget, self, {a1}); }
inline s32 GuiManager_ResetScreens(Word self) { return callVia<s32>(k3_00AA0F70, game::exe::fn::guiManager::resetScreens, self); }
inline float* GuiWidget_GetSize(Word self) { return callVia<float*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool AutoTest_Step(Word self, Word a1) { return callVia<bool>(k3_00427190, game::exe::fn::autoTest::step, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return callVia<AutoTest*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline bool MoviePlayer_IsPlaying(Word self) { return callVia<bool>(k3_004F89A0, game::exe::fn::other::BSP_MoviePlayer_IsPlaying, self); }
inline s32 MoviePlayer_Stop(Word self) { return callVia<s32>(k3_004F8AC0, game::exe::fn::other::BSP_MoviePlayer_Stop, self); }
inline Object_15* function_4F9360(Word self, Word a1) { return callVia<Object_15*>(k3_004F9360, game::exe::fn::menu::fn_4F9360, self, {a1}); }
inline Object_26* TacticalLibraryView_PreviousEntry(Word self) { return callVia<Object_26*>(k3_004FA8F0, game::exe::fn::other::BSP_TacticalLibraryView_PreviousEntry, self); }
inline Object_27* function_4FA960(Word self) { return callVia<Object_27*>(k3_004FA960, game::exe::fn::menu::fn_4FA960, self); }
inline Object_28* TacticalLibraryView_NextEntry(Word self) { return callVia<Object_28*>(k3_004FAA00, game::exe::fn::other::BSP_TacticalLibraryView_NextEntry, self); }
inline s32 TacticalLibrary_FindEntryById(Word self, Word a1) { return callVia<s32>(k3_004FB090, game::exe::fn::other::BSP_TacticalLibrary_FindEntryById, self, {a1}); }
inline bool TacticalLibraryScreen_IsEntryUnlocked(Word self) { return callVia<bool>(k3_004FC9D0, game::exe::fn::other::BSP_TacticalLibraryScreen_IsEntryUnlocked, self); }
inline LoadingQueue* LoadingQueue_GetInstance(Word self) { return callVia<LoadingQueue*>(k3_004FDE20, game::exe::fn::other::BSP_LoadingQueue_GetInstance, self); }
inline s32 TacticalLibraryScreen_PlayEntryMovie(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_PlayEntryMovie, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 FrontEnd_ShowDifficultySelect(Word self) { return callVia<s32>(k3_004FF6F0, game::exe::fn::other::BSP_FrontEnd_ShowDifficultySelect, self); }
inline s32 TacticalLibraryScreen_ShowUnlocksPage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_ShowUnlocksPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_ShowOrderOfBattlePage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_ShowOrderOfBattlePage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LoadingQueue_StopAndWait(Word self) { return callVia<s32>(k3_005092E0, game::exe::fn::other::BSP_LoadingQueue_StopAndWait, self); }
inline s32 TacticalLibraryScreen_ToggleView(Word self) { return callVia<s32>(k3_00511B40, game::exe::fn::other::BSP_TacticalLibraryScreen_ToggleView, self); }
inline s32 TacticalLibraryScreen_SelectOrderOfBattleSide(Word self, Word a1) { return callVia<s32>(k3_00511BF0, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid, self, {a1}); }
inline s32 TacticalLibraryScreen_SwitchView(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_SwitchView, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_OpenOrderOfBattleView(Word self) { return callVia<s32>(k3_00514FB0, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenOrderOfBattleView, self); }
inline s32 TacticalLibraryScreen_UpdateTutorialMovie(Word self, Word a1) { return callVia<s32>(k3_00515050, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie, self, {a1}); }
inline s32 TacticalLibraryScreen_Back(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_Back, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_StepCarousel(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_StepCarousel, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 TacticalLibraryScreen_ApplyNoseArt(Word self) { return callVia<s32>(k3_005161C0, game::exe::fn::other::BSP_TacticalLibraryScreen_ApplyNoseArt, self); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 MainMenu_PlaySelectedMission(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::script::BSP_MainMenu_PlaySelectedMission, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, game::exe::fn::hud::BSP_GuiScroller_Update, self, {a1}); }
}
}
