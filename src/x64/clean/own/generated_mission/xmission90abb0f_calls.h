// xmission90abb0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission90abb0f_types.h"

namespace game::xmission90abb0f {
constexpr u32 kTable_LuaBinding = game::exe::vtable::LuaBinding2;   // table of functions
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
namespace exe {
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return callVia<s32>(k3_004FBD20, game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator, self); }
inline s32 function_57F350(Word self) { return callVia<s32>(k3_0057F350, game::exe::fn::other::fn_57F350, self); }
inline s32 function_57F3C0(Word self) { return callVia<s32>(k3_0057F3C0, game::exe::fn::other::fn_57F3C0, self); }
inline s32 function_57F430(Word self) { return callVia<s32>(k3_0057F430, game::exe::fn::other::fn_57F430, self); }
inline s32 function_57F4A0(Word self) { return callVia<s32>(k3_0057F4A0, game::exe::fn::other::fn_57F4A0, self); }
inline s32 function_57F510(Word self) { return callVia<s32>(k3_0057F510, game::exe::fn::other::fn_57F510, self); }
inline s32 function_57F920(Word self) { return callVia<s32>(k3_0057F920, game::exe::fn::other::fn_57F920, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, game::exe::fn::mission::sendToAll, self, {a1, a2}); }
}
}
