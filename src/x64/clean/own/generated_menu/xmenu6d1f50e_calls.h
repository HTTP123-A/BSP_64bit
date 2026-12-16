// xmenu6d1f50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu6d1f50e_types.h"

namespace game::xmenu6d1f50e {
constexpr u32 kTable_UnitDebugInspector = 0xCFB9A8;   // table of functions
constexpr u32 kTable_UnitDebugInspector_ = 0xCFB9AC;   // table of functions
constexpr u32 kTable_UnitDebugInspector__ = 0xCFB9A0;   // table of functions
constexpr u32 kTable_vtable_CFB978 = 0xCFB978;   // table of functions
constexpr u32 kText_flooded_3_3f = 0xCFB990;   // "flooded: %3.3f"
constexpr u32 kText_s = 0xCEB484;   // "%s"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline float& g_E19970 = global<float>(0xE19970);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
template <class... A> s32 DiagnosticPrintf(A... a) { return call<s32>(0x4C7070, 0, {Word(a)...}); }
inline s32 function_4D63D0(Word self, Word a1) { return callVia<s32>(k3_004D63D0, 0x4D63D0, self, {a1}); }
inline Object_8* function_6D8870(Word self, Word a1, Word a2) { return call<Object_8*>(0x6D8870, self, {a1, a2}); }
inline s32 function_6D9BF0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6D9BF0, self, {a1, a2, a3}); }
inline s32 function_6DA5B0(Word self, Word a1, Word a2) { return call<s32>(0x6DA5B0, self, {a1, a2}); }
inline s32 GuiElement_ApplyHighlightPulse(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x6DBAC0, self, edx_, {a1, a2, a3}); }
template <class... A> s32 UnitDebugInspector_PrintFlooded(Word self, A... a) { return callVia<s32>(k3_006FB750, 0x6FB750, self, {Word(a)...}); }
inline s32 UnitDebugInspector_PrintLine(Word self, Word a1) { return callVia<s32>(k3_006FB7C0, 0x6FB7C0, self, {a1}); }
inline s32 UnitDebugInspector_PrintUnitPanel(Word self, Word a1) { return callVia<s32>(k3_006FBAD0, 0x6FBAD0, self, {a1}); }
inline float LeakManager_FloodedFraction(Word self) { return callFloatVia(k3_0074FA80, 0x74FA80, self); }
}
}
