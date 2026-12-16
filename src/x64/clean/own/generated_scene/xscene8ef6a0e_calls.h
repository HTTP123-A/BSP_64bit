// xscene8ef6a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8ef6a0e_types.h"

namespace game::xscene8ef6a0e {
constexpr u32 kText__0gN = 0xCE89D4;   // "0gN"
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline Object_10* NativeString_Duplicate(Word self) { return callVia<Object_10*>(k3_00438E40, 0x438E40, self); }
inline s32 function_8EEED0(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x8EEED0, self, edx_, {a1, a2, a3}); }
inline u8 HexDigit_Value(Word self) { return callVia<u8>(k3_008EF6A0, 0x8EF6A0, self); }
inline Object_10* SceneProperty_ReleaseArrayBlock(Word self) { return callVia<Object_10*>(k3_008F03F0, 0x8F03F0, self); }
}
}
