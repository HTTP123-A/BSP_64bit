// xsoundacd9e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsoundacd9e0e_types.h"

namespace game::xsoundacd9e0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_GuiSound = game::exe::var::rdata::rdata_D5CFD0;   // table of functions
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
namespace exe {
inline s32 UIContext_Construct(Word self, Word a1) { return callVia<s32>(k3_00AA9390, game::exe::fn::menu::constructWidget, self, {a1}); }
}
}
