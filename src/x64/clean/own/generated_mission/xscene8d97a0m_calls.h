// xscene8d97a0m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8d97a0m_types.h"

namespace game::xscene8d97a0m {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText__0Xv = 0xD0366C;   // "0Xv"
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
inline Ref<Object_13>& g_E198C4 = global<Ref<Object_13>>(0xE198C4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 HudPowerupManagerScreen_RebuildLists(Word self) { return call<s32>(0x61B0F0, self); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, 0x76A9F0, self, {a1, a2}); }
inline s32 PowerupItem_ReleaseModifiers(Word self) { return callVia<s32>(k3_008E6230, 0x8E6230, self); }
inline s32 SessionMessage67_ConstructFromClass(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x8E6E00, self, {a1, a2, a3, a4, a5}); }
}
}
