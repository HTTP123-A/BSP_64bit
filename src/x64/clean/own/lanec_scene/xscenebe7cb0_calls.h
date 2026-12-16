// xscenebe7cb0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebe7cb0_types.h"

namespace game::xscenebe7cb0 {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty;
constexpr u32 kFunction_NativeString_DestroyStorage = game::exe::fn::other::BSP_NativeString_DestroyStorage;
namespace exe {
inline s32 StreamReader_AssignStream(Word self, Word a1) { return callVia<s32>(k3_00BF0430, game::exe::fn::files::BSP_StreamReader_AssignStream, self, {a1}); }
inline s32 StreamReader_Construct(Word self) { return callVia<s32>(k3_00BF09A0, game::exe::fn::files::BSP_StreamReader_Construct, self); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
}
}
