// xmenu65d220e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu65d220e_types.h"

namespace game::xmenu65d220e {
constexpr u32 kText_Section = 0xCF4C5C;   // "_Section"
constexpr u32 kText_circle_HL_Icon = 0xCF4DC0;   // "circle_HL_Icon"
constexpr u32 kText_circle_L_Icon = 0xCF670C;   // "circle_L_Icon"
constexpr u32 kText_circle_full = 0xCF4C4C;   // "circle_full_"
constexpr u32 kText_circle_s_Icon = 0xCF698C;   // "circle_s_Icon"
constexpr u32 kText_circle_small_01_Group = 0xCF4DA8;   // "circle_small_01_Group"
constexpr u32 kText_circle_small_02_Group = 0xCF4D90;   // "circle_small_02_Group"
constexpr u32 kText_icon_L_Icon = 0xCF4DDC;   // "icon_L_Icon"
constexpr u32 kText_icon_s_Icon = 0xCF6980;   // "icon_s_Icon"
constexpr u32 kText_number_Text = 0xCF4DD0;   // "number_Text"
namespace exe {
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_5A69B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x5A69B0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_23* function_659B40() { return call<Object_23*>(0x659B40, 0); }
inline s32 HudSupportManagerScreen_SelectValue(Word self, Word a1) { return callVia<s32>(k3_0065C9A0, 0x65C9A0, self, {a1}); }
inline s32 function_65CE20(Word self, Word a1) { return call<s32>(0x65CE20, self, {a1}); }
inline s32 HudRadialIcon_SetLargeIconAlpha(Word a1, Word a2) { return callVia<s32>(k3_0065E870, 0x65E870, 0, {a1, a2}); }
inline s32 SupportManager_PlayUnavailableSound(Word self) { return callVia<s32>(k3_0065F170, 0x65F170, self); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6641B0, self, {a1, a2, a3, a4, a5}); }
inline Object_27* function_665530(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_27*>(0x665530, self, {a1, a2, a3, a4}); }
inline Object_31* function_665710(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_31*>(0x665710, self, {a1, a2, a3, a4}); }
inline u32 function_951F10(Word self) { return callVia<u32>(k3_00951F10, 0x951F10, self); }
}
}
