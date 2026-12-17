// xscene46b240m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene46b240m_types.h"

namespace game::xscene46b240m {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline s32& g_E18538 = global<s32>(game::exe::var::data::data_E18538);
inline Ref<Ref<Object_3>>& g_E1853C = global<Ref<Ref<Object_3>>>(game::exe::var::data::data_E1853C);
inline u32& g_E18548 = global<u32>(game::exe::var::data::data_E18548);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_48F4E0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048F4E0, game::exe::fn::shared::fn_48F4E0, self, {a1, a2}); }
inline s32 STL_BitVector_CopyBackward(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_004916A0, game::exe::fn::other::STL_BitVector_CopyBackward_004916A0, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
}
}
