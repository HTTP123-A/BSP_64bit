// xmenu5ee520m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5ee520m_types.h"

namespace game::xmenu5ee520m {
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
namespace exe {
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline float* GuiWidget_GetSize(Word self) { return call<float*>(0xAA6740, self); }
inline Object_12* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Object_12*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return call<s32>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 function_5DABA0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x5DABA0, self, {a1, a2, a3, a4}); }
inline s32 function_5EDD70(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5EDD70, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5EE3B0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x5EE3B0, self, {a1, a2, a3, a4}); }
inline bool Objective_IsShownInHud(Word self) { return call<bool>(0x8DA140, self); }
inline s32 function_8DA180(Word self) { return callVia<s32>(k3_008DA180, 0x8DA180, self); }
}
}
