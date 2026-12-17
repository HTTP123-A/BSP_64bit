// xmenu466020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu466020e_types.h"

namespace game::xmenu466020e {
constexpr u32 kTable_MovieAction = game::exe::var::rdata::rdata_CE5540;   // table of functions
constexpr u32 kTable_MovieAction_ = game::exe::var::rdata::rdata_CE5548;   // table of functions
constexpr u32 kTable_MovieAction__ = game::exe::var::rdata::rdata_CE5550;   // table of functions
constexpr u32 kTable_MovieAction___ = game::exe::var::rdata::rdata_CE5560;   // table of functions
constexpr u32 kTable_MovieAction____ = game::exe::var::rdata::rdata_CE5570;   // table of functions
constexpr u32 kTable_MovieAction_____ = game::exe::var::rdata::rdata_CE5590;   // table of functions
constexpr u32 kTable_MovieAction______ = game::exe::var::rdata::rdata_CE5598;   // table of functions
constexpr u32 kText_LF = game::exe::var::text::LF;   // "@LF"
constexpr u32 kText__0JF = game::exe::var::text::n0JF;   // "0JF"
constexpr u32 kText_pMF = game::exe::var::text::pMF;   // "pMF"
inline Ref<Object_4>& g_E188B4 = global<Ref<Object_4>>(game::exe::var::scene::newestPool);
inline Ref<Object_3>& g_E198C4 = global<Ref<Object_3>>(game::exe::var::view);
namespace exe {
inline s32 MovieAction_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_00465B60, game::exe::fn::movie::newAction, self, {a1}); }
inline s32 HudNarrativeScreen_ArmBlackoutFade(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B9BA0, game::exe::fn::hudNarrativeScreen::armBlackoutFade, self, {a1, a2, a3}); }
}
}
