// xships804300e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships804300e_types.h"

namespace game::xships804300e {
constexpr u32 kTable_ReconDetectionRecord = game::exe::vtable::Sighting;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_F874C8 = global<s32>(game::exe::var::data::data_F874C8);
inline s32& g_F874E4 = global<s32>(game::exe::var::data::data_F874E4);
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, game::exe::fn::mission::endLink, self); }
inline s32 TMPL_IntArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00804090, game::exe::fn::other::TMPL_IntArray_Resize_00804090, self, {a1}); }
inline s32 Recon_DestroySlot(Word self) { return callVia<s32>(k3_00805240, game::exe::fn::other::BSP_Recon_DestroySlot, self); }
}
}
