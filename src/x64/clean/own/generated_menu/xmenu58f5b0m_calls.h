// xmenu58f5b0m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu58f5b0m_types.h"

namespace game::xmenu58f5b0m {
constexpr u32 kText_BG_01_Group = game::exe::var::text::BG_01_Group;   // "BG_01_Group"
constexpr u32 kText__1_pri_Group = game::exe::var::text::n1_pri_Group;   // "1_pri_Group"
constexpr u32 kText__1_pri_objective_Group = game::exe::var::text::n1_pri_objective_Group;   // "1_pri_objective_Group"
constexpr u32 kText__1_sec_Group = game::exe::var::text::n1_sec_Group;   // "1_sec_Group"
constexpr u32 kText__1_sec_objective_Group = game::exe::var::text::n1_sec_objective_Group;   // "1_sec_objective_Group"
constexpr u32 kText_pri_Group = game::exe::var::text::pri_Group;   // "_pri_Group"
constexpr u32 kText_pri_objective_Group = game::exe::var::text::pri_objective_Group;   // "_pri_objective_Group"
constexpr u32 kText_sec_Group = game::exe::var::text::sec_Group;   // "_sec_Group"
constexpr u32 kText_sec_objective_Group = game::exe::var::text::sec_objective_Group;   // "_sec_objective_Group"
inline Ref<Object_8>& g_E198AC = global<Ref<Object_8>>(game::exe::var::menus::main);
namespace exe {
inline char* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<char*>(game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_FromInt(Word self, Word a1) { return call<String*>(game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 function_51AEB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0051AEB0, game::exe::fn::other::fn_51AEB0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_51C5F0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_51C5F0, self, {a1, a2, a3, a4}); }
inline Ref<GuiWidget>* STL_BriefingPageMap_Index(Word self, Word a1) { return call<Ref<GuiWidget>*>(game::exe::fn::other::STL_BriefingPageMap_Index_0051cc90, self, {a1}); }
inline MissionRecord* MainMenu_GetSelectedMission() { return call<MissionRecord*>(game::exe::fn::script::BSP_MainMenu_GetSelectedMission, 0); }
inline s32 MissionRecord_SideIndex(Word self) { return callVia<s32>(k3_005C27E0, game::exe::fn::script::BSP_MissionRecord_SideIndex, self); }
}
}
