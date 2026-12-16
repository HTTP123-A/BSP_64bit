// xsharedcd7f90_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd7f90_lc4_types.h"

namespace game::xsharedcd7f90_lc4 {
constexpr u32 kFunction_CE0E70 = game::exe::fn::shared::fn_CE0E70;
constexpr u32 kText_c3dNodeAnimator = game::exe::var::text::c3dNodeAnimator;   // "c3dNodeAnimator"
inline u8& g_10900C5 = global<u8>(game::exe::var::data::data_10900C5);
inline s32& g_10900E0 = global<s32>(game::exe::var::data::data_10900E0);
inline s32& g_10900E4 = global<s32>(game::exe::var::data::data_10900E4);
inline s32& g_10900E8 = global<s32>(game::exe::var::data::data_10900E8);
inline s32& g_109DB84 = global<s32>(game::exe::var::scene::rootTypeId);
namespace exe {
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, game::exe::fn::scene::rootType, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline Object_1* TypeId_GetCounterSingleton(Word self) { return callVia<Object_1*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
