// xphysicsc4d5a0_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysicsc4d5a0_lc2_types.h"

namespace game::xphysicsc4d5a0_lc2 {

namespace exe {
inline Object_4* operator_new(Word a1) { return call<Object_4*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 DynRing_InitializeIndices(Word esi_) { return callWith<s32>(0xC33510, {{&Cpu::esi, esi_}}, {}); }
inline s32 DynRing_TestNext(Word self) { return call<s32>(0xC41190, self); }
inline s32 DynRing_TestPrevious(Word self) { return call<s32>(0xC41230, self); }
inline s32 DynRing_PrepareChain(Word esi_) { return callWith<s32>(0xC4D370, {{&Cpu::esi, esi_}}, {}); }
inline s32 DYN_Vector4_CopyConstruct(Word ebx_, Word esi_) { return callWith<s32>(0x40D7B0, {{&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {}); }
}
}
