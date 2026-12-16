// xmenu682150e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu682150e_types.h"

namespace game::xmenu682150e {
constexpr u32 kFunction_PointerSlot_ConstructNull = 0x4BA0D0;
constexpr u32 kFunction_PointerSlot_ConstructNull_ = 0x54D440;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = 0x4C3810;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy_ = 0x524180;
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_Advanced_Hint_Stall = 0xCF7298;   // "Advanced_Hint_Stall"
constexpr u32 kText_GUI_Warning = 0xCF7214;   // "GUI_Warning"
constexpr u32 kText_first_Group = 0xCF7208;   // "first_Group"
constexpr u32 kText_h = 0xCF7184;   // "@!h"
constexpr u32 kText_ingame_warning_exitezone = 0xCF727C;   // "ingame.warning_exitezone"
constexpr u32 kText_ingame_warning_o2 = 0xCF724C;   // "ingame.warning_o2"
constexpr u32 kText_ingame_warning_stall = 0xCF72AC;   // "ingame.warning_stall"
constexpr u32 kText_second_1_Icon = 0xCF7230;   // "second_1_Icon"
constexpr u32 kText_second_2_Icon = 0xCF7220;   // "second_2_Icon"
constexpr u32 kText_second_Group = 0xCF71C8;   // "second_Group"
constexpr u32 kText_second_Text = 0xCF7240;   // "second_Text"
constexpr u32 kText_third_Group = 0xCF71BC;   // "third_Group"
constexpr u32 kText_warning_1_Icon = 0xCF71E8;   // "warning_1_Icon"
constexpr u32 kText_warning_2_Icon = 0xCF71D8;   // "warning_2_Icon"
constexpr u32 kText_warning_2_text = 0xCF71AC;   // "warning_2_text"
constexpr u32 kText_warning_text = 0xCF71F8;   // "warning_text"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(0xF8BBE8);
namespace exe {
inline Ref<Object_9>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return call<Ref<Object_9>*>(0xA83FD0, self, {a1, a2}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 HudWarningScreen_PlayWarningSound(Word self, Word a1) { return callVia<s32>(k3_00682800, 0x682800, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
}
}
