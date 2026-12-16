// xphysicsc40a30_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysicsc40a30_lc2_types.h"

namespace game::xphysicsc40a30_lc2 {

namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Object_2* malloc(Word a1) { return call<Object_2*>(game::exe::fn::shared::malloc, 0, {a1}); }
inline s32 DynPairReferences_Append(Word esi_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_DynPairReferences_Append_00C37390, {{&Cpu::esi, esi_}}, {a1}); }
}
}
