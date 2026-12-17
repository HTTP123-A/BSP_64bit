// xmenu682150e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu682150e_types.h"

namespace game::xmenu682150e {
constexpr u32 kFunction_PointerSlot_ConstructNull = game::exe::fn::other::BSP_PointerSlot_ConstructNull_004ba0d0;
constexpr u32 kFunction_PointerSlot_ConstructNull_ = game::exe::fn::other::BSP_PointerSlot_ConstructNull_0054d440;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_004c3810;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy_ = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_00524180;
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_Advanced_Hint_Stall = game::exe::var::text::Advanced_Hint_Stall;   // "Advanced_Hint_Stall"
constexpr u32 kText_GUI_Warning = game::exe::var::text::GUI_Warning;   // "GUI_Warning"
constexpr u32 kText_first_Group = game::exe::var::text::first_Group;   // "first_Group"
constexpr u32 kText_h = game::exe::var::rdata::rdata_CF7184;   // "@!h"
constexpr u32 kText_ingame_warning_exitezone = game::exe::var::text::ingame_warning_exitezone;   // "ingame.warning_exitezone"
constexpr u32 kText_ingame_warning_o2 = game::exe::var::text::ingame_warning_o2;   // "ingame.warning_o2"
constexpr u32 kText_ingame_warning_stall = game::exe::var::text::ingame_warning_stall;   // "ingame.warning_stall"
constexpr u32 kText_second_1_Icon = game::exe::var::text::second_1_Icon;   // "second_1_Icon"
constexpr u32 kText_second_2_Icon = game::exe::var::text::second_2_Icon;   // "second_2_Icon"
constexpr u32 kText_second_Group = game::exe::var::text::second_Group;   // "second_Group"
constexpr u32 kText_second_Text = game::exe::var::text::second_Text;   // "second_Text"
constexpr u32 kText_third_Group = game::exe::var::text::third_Group;   // "third_Group"
constexpr u32 kText_warning_1_Icon = game::exe::var::text::warning_1_Icon;   // "warning_1_Icon"
constexpr u32 kText_warning_2_Icon = game::exe::var::text::warning_2_Icon;   // "warning_2_Icon"
constexpr u32 kText_warning_2_text = game::exe::var::text::warning_2_text;   // "warning_2_text"
constexpr u32 kText_warning_text = game::exe::var::text::warning_text;   // "warning_text"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(game::exe::var::data::soundSamples);
namespace exe {
inline Ref<Object_9>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return callVia<Ref<Object_9>*>(k3_00A83FD0, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, self, {a1, a2}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 HudWarningScreen_PlayWarningSound(Word self, Word a1) { return callVia<s32>(k3_00682800, game::exe::fn::hud::BSP_HudWarningScreen_PlayWarningSound, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
}
}
