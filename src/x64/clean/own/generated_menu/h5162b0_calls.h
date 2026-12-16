#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5162b0_types.h"

namespace game::h5162b0 {
constexpr u32 kText_globals_3dview = 0xCEB430;   // "globals.3dview"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_change = 0xCEB410;   // "globals.change"
constexpr u32 kText_globals_continue = 0xCEB460;   // "globals.continue"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = 0xCEB3FC;   // "globals.scroll_menu"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline Ref<MoviePlayer>& g_E18D48 = global<Ref<MoviePlayer>>(0xE18D48);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline Ref<Object_11>& g_E198AC = global<Ref<Object_11>>(0xE198AC);
inline u8& g_F88A30 = global<u8>(0xF88A30);
namespace exe {
inline s32 SoundStream_RequestFadeIn(Word self) { return callVia<s32>(k3_00A85C20, 0xA85C20, self); }
inline s32 SoundStream_Start(Word self, Word a1) { return callVia<s32>(k3_00A867B0, 0xA867B0, self, {a1}); }
inline GuiWidget* STL_inst(Word self, Word a1) { return call<GuiWidget*>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline Object_24* function_A9CA00(Word self) { return call<Object_24*>(0xA9CA00, self); }
inline GuiWidget* GuiManager_SelectHighlightWidget(Word self, Word a1) { return call<GuiWidget*>(0xAA0F50, self, {a1}); }
inline s32 GuiManager_ResetScreens(Word self) { return call<s32>(0xAA0F70, self); }
inline float* GuiWidget_GetSize(Word self) { return call<float*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool AutoTest_Step(Word self, Word a1) { return call<bool>(0x427190, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return call<AutoTest*>(0x4C1E90, self); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline bool MoviePlayer_IsPlaying(Word self) { return call<bool>(0x4F89A0, self); }
inline s32 MoviePlayer_Stop(Word self) { return call<s32>(0x4F8AC0, self); }
inline Object_15* function_4F9360(Word self, Word a1) { return callVia<Object_15*>(k3_004F9360, 0x4F9360, self, {a1}); }
inline Object_26* TacticalLibraryView_PreviousEntry(Word self) { return call<Object_26*>(0x4FA8F0, self); }
inline Object_27* function_4FA960(Word self) { return callVia<Object_27*>(k3_004FA960, 0x4FA960, self); }
inline Object_28* TacticalLibraryView_NextEntry(Word self) { return callVia<Object_28*>(k3_004FAA00, 0x4FAA00, self); }
inline s32 TacticalLibrary_FindEntryById(Word self, Word a1) { return callVia<s32>(k3_004FB090, 0x4FB090, self, {a1}); }
inline bool TacticalLibraryScreen_IsEntryUnlocked(Word self) { return call<bool>(0x4FC9D0, self); }
inline LoadingQueue* LoadingQueue_GetInstance(Word self) { return call<LoadingQueue*>(0x4FDE20, self); }
inline s32 TacticalLibraryScreen_PlayEntryMovie(Word self, Word ebx_) { return callWith<s32>(0x4FF580, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 FrontEnd_ShowDifficultySelect(Word self) { return callVia<s32>(k3_004FF6F0, 0x4FF6F0, self); }
inline s32 TacticalLibraryScreen_ShowUnlocksPage(Word self, Word ebx_) { return callWith<s32>(0x4FFD00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_ShowOrderOfBattlePage(Word self, Word ebx_) { return callWith<s32>(0x4FFF20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LoadingQueue_StopAndWait(Word self) { return call<s32>(0x5092E0, self); }
inline s32 TacticalLibraryScreen_ToggleView(Word self) { return callVia<s32>(k3_00511B40, 0x511B40, self); }
inline s32 TacticalLibraryScreen_SelectOrderOfBattleSide(Word self, Word a1) { return callVia<s32>(k3_00511BF0, 0x511BF0, self, {a1}); }
inline s32 TacticalLibraryScreen_SwitchView(Word self, Word ebx_) { return callWith<s32>(0x514C20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_OpenOrderOfBattleView(Word self) { return call<s32>(0x514FB0, self); }
inline s32 TacticalLibraryScreen_UpdateTutorialMovie(Word self, Word a1) { return call<s32>(0x515050, self, {a1}); }
inline s32 TacticalLibraryScreen_Back(Word self, Word ebx_) { return callWith<s32>(0x515E00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_StepCarousel(Word self, Word ebx_, Word a1) { return callWith<s32>(0x516010, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 TacticalLibraryScreen_ApplyNoseArt(Word self) { return call<s32>(0x5161C0, self); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 MainMenu_PlaySelectedMission(Word self, Word ebx_) { return callWith<s32>(0x5922F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, 0x683820, self, {a1}); }
}
}
