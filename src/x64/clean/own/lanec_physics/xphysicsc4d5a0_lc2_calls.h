// xphysicsc4d5a0_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysicsc4d5a0_lc2_types.h"

namespace game::xphysicsc4d5a0_lc2 {

namespace exe {
inline Object_4* operator_new(Word a1) { return call<Object_4*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 DynRing_InitializeIndices(Word esi_) { return callWith<s32>(game::exe::fn::app::BSP_DynRing_InitializeIndices_00C33510, {{&Cpu::esi, esi_}}, {}); }
inline s32 DynRing_TestNext(Word self) { return callVia<s32>(k3_00C41190, game::exe::fn::other::BSP_DynRing_TestNext_00C41190, self); }
inline s32 DynRing_TestPrevious(Word self) { return callVia<s32>(k3_00C41230, game::exe::fn::other::BSP_DynRing_TestPrevious_00C41230, self); }
inline s32 DynRing_PrepareChain(Word esi_) { return callWith<s32>(game::exe::fn::other::BSP_DynRing_PrepareChain_00C4D370, {{&Cpu::esi, esi_}}, {}); }
inline s32 DYN_Vector4_CopyConstruct(Word ebx_, Word esi_) { return callWith<s32>(game::exe::fn::other::DYN_Vector4_CopyConstruct_0040D7B0, {{&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {}); }
}
}
