// xsharedcd8f40_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8f40_lc4_types.h"

namespace game::xsharedcd8f40_lc4 {
constexpr u32 kText_cFile = game::exe::var::text::cFile;   // "cFile"
constexpr u32 kText_cRoot = game::exe::var::text::cRoot;   // "cRoot"
inline u8& g_109DB54 = global<u8>(game::exe::var::data::data_109DB54);
inline s32& g_109DB58 = global<s32>(game::exe::var::data::data_109DB58);
inline s32& g_109DB5C = global<s32>(game::exe::var::data::data_109DB5C);
inline s32& g_109DB60 = global<s32>(game::exe::var::data::data_109DB60);
inline u8& g_109DB80 = global<u8>(game::exe::var::data::data_109DB80);
inline s32& g_109DB84 = global<s32>(game::exe::var::scene::rootTypeId);
inline s32& g_109DB88 = global<s32>(game::exe::var::data::data_109DB88);
namespace exe {
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, game::exe::fn::scene::rootType, self); }
inline Object_1* TypeId_GetCounterSingleton(Word self) { return callVia<Object_1*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
