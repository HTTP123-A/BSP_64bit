// xoceanbb0c90_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xoceanbb0c90_types.h"

namespace game::xoceanbb0c90 {
constexpr u32 kTable_CoastMesh = game::exe::var::rdata::rdata_D640E4;   // table of functions
constexpr u32 kText_coast1_dat = game::exe::var::text::coast1_dat;   // "coast1.dat"
constexpr u32 kText_foamcoast_dds = game::exe::var::text::foamcoast_dds;   // "foamcoast.dds"
constexpr u32 kText_foamwave_dds = game::exe::var::text::foamwave_dds;   // "foamwave.dds"
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 WeakOwner_Construct(Word self) { return callVia<s32>(k3_00925490, game::exe::fn::render::startLinked, self); }
inline s32 WeakOwner_Destroy(Word self) { return callVia<s32>(k3_00925540, game::exe::fn::render::endLinked, self); }
}
}
