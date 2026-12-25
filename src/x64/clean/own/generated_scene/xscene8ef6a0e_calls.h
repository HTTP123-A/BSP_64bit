// xscene8ef6a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8ef6a0e_types.h"

namespace game::xscene8ef6a0e {
constexpr u32 kText__0gN = game::exe::var::text::scenePropertyTable;   // "0gN"
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline Object_10* NativeString_Duplicate(Word self) { return callVia<Object_10*>(k3_00438E40, game::exe::fn::text::duplicateOnHeap, self); }
inline s32 function_8EEED0(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_008EEED0, game::exe::fn::scene::fn_8EEED0, self, edx_, {a1, a2, a3}); }
inline u8 HexDigit_Value(Word self) { return callVia<u8>(k3_008EF6A0, game::exe::fn::other::BSP_HexDigit_Value, self); }
inline Object_10* SceneProperty_ReleaseArrayBlock(Word self) { return callVia<Object_10*>(k3_008F03F0, game::exe::fn::other::BSP_SceneProperty_ReleaseArrayBlock, self); }
}
}
