// xrenderb1d0b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb1d0b0_types.h"

namespace game::xrenderb1d0b0 {
constexpr u32 kTable_RenderLabelLock = 0xD5E5D8;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_F8D43C = global<s32>(0xF8D43C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
}
}
