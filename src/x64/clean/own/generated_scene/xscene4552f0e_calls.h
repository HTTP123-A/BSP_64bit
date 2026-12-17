// xscene4552f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4552f0e_types.h"

namespace game::xscene4552f0e {
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline Object_14* function_456D30(Word self, Word a1) { return callVia<Object_14*>(k3_00456D30, game::exe::fn::scene::fn_456D30, self, {a1}); }
inline Object_14* function_457FF0(Word self, Word a1) { return callVia<Object_14*>(k3_00457FF0, game::exe::fn::scene::fn_457FF0, self, {a1}); }
inline CString* SceneTokenizer_PeekToken(Word self) { return callVia<CString*>(k3_008D8A70, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, self); }
}
}
