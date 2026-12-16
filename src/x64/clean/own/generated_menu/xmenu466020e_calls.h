// xmenu466020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu466020e_types.h"

namespace game::xmenu466020e {
constexpr u32 kTable_MovieAction = 0xCE5540;   // table of functions
constexpr u32 kTable_MovieAction_ = 0xCE5548;   // table of functions
constexpr u32 kTable_MovieAction__ = 0xCE5550;   // table of functions
constexpr u32 kTable_MovieAction___ = 0xCE5560;   // table of functions
constexpr u32 kTable_MovieAction____ = 0xCE5570;   // table of functions
constexpr u32 kTable_MovieAction_____ = 0xCE5590;   // table of functions
constexpr u32 kTable_MovieAction______ = 0xCE5598;   // table of functions
constexpr u32 kText_LF = 0xCE5578;   // "@LF"
constexpr u32 kText__0JF = 0xCE5568;   // "0JF"
constexpr u32 kText_pMF = 0xCE5580;   // "pMF"
inline Ref<Object_4>& g_E188B4 = global<Ref<Object_4>>(0xE188B4);
inline Ref<Object_3>& g_E198C4 = global<Ref<Object_3>>(0xE198C4);
namespace exe {
inline s32 MovieAction_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_00465B60, 0x465B60, self, {a1}); }
inline s32 HudNarrativeScreen_ArmBlackoutFade(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x5B9BA0, self, {a1, a2, a3}); }
}
}
