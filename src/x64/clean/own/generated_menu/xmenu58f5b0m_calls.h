// xmenu58f5b0m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu58f5b0m_types.h"

namespace game::xmenu58f5b0m {
constexpr u32 kText_BG_01_Group = 0xCEC880;   // "BG_01_Group"
constexpr u32 kText__1_pri_Group = 0xCEC85C;   // "1_pri_Group"
constexpr u32 kText__1_pri_objective_Group = 0xCEC868;   // "1_pri_objective_Group"
constexpr u32 kText__1_sec_Group = 0xCEC814;   // "1_sec_Group"
constexpr u32 kText__1_sec_objective_Group = 0xCEC820;   // "1_sec_objective_Group"
constexpr u32 kText_pri_Group = 0xCEC838;   // "_pri_Group"
constexpr u32 kText_pri_objective_Group = 0xCEC844;   // "_pri_objective_Group"
constexpr u32 kText_sec_Group = 0xCEC7F0;   // "_sec_Group"
constexpr u32 kText_sec_objective_Group = 0xCEC7FC;   // "_sec_objective_Group"
inline Ref<Object_8>& g_E198AC = global<Ref<Object_8>>(0xE198AC);
namespace exe {
inline char* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<char*>(0xAA7E00, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_FromInt(Word self, Word a1) { return call<String*>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 function_51AEB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x51AEB0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_51C5F0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x51C5F0, self, {a1, a2, a3, a4}); }
inline Ref<GuiWidget>* STL_BriefingPageMap_Index(Word self, Word a1) { return call<Ref<GuiWidget>*>(0x51CC90, self, {a1}); }
inline MissionRecord* MainMenu_GetSelectedMission() { return call<MissionRecord*>(0x5806A0, 0); }
inline s32 MissionRecord_SideIndex(Word self) { return callVia<s32>(k3_005C27E0, 0x5C27E0, self); }
}
}
