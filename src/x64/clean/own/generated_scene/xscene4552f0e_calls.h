// xscene4552f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4552f0e_types.h"

namespace game::xscene4552f0e {
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline Object_14* function_456D30(Word self, Word a1) { return callVia<Object_14*>(k3_00456D30, 0x456D30, self, {a1}); }
inline Object_14* function_457FF0(Word self, Word a1) { return callVia<Object_14*>(k3_00457FF0, 0x457FF0, self, {a1}); }
inline CString* SceneTokenizer_PeekToken(Word self) { return call<CString*>(0x8D8A70, self); }
}
}
