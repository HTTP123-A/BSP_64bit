// xeffectsafec20_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsafec20_types.h"

namespace game::xeffectsafec20 {

namespace exe {
inline s32 TMPL_PointerArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00AFEB60, game::exe::fn::other::TMPL_PointerArray_Reserve_00afeb60, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
