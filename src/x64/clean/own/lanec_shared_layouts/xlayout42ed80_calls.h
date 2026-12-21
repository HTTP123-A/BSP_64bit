// xlayout42ed80_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout42ed80_types.h"

namespace game::xlayout42ed80 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_CommandControllerBase = game::exe::var::rdata::rdata_CFD99C;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen = game::exe::var::rdata::rdata_CF4914;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen_ = game::exe::var::rdata::rdata_CF490C;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen__ = game::exe::var::rdata::rdata_CF48F4;   // table of functions
constexpr u32 kTable_MotherShipSite = game::exe::vtable::Watcher;   // table of functions
constexpr u32 kTable_PlaneNeighbours = game::exe::var::rdata::rdata_D06B88;   // table of functions
constexpr u32 kTable_PlaneNeighbours_ = game::exe::var::rdata::rdata_D06C58;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline float& g_109048C = global<float>(game::exe::var::data::data_109048C);
namespace exe {
inline float OceanSpectrum_PhillipsTerm(Word self, Word a1, Word a2) { return callFloatVia(k3_00B94CA0, game::exe::fn::ocean::BSP_OceanSpectrum_PhillipsTerm, self, {a1, a2}); }
inline s32 RandomState_Seed(Word self, Word a1) { return callVia<s32>(k3_00BF0CF0, game::exe::fn::other::BSP_RandomState_Seed, self, {a1}); }
inline float RandomState_NormalFloat(Word self, Word a1, Word a2) { return callFloatVia(k3_00BF0DF0, game::exe::fn::other::BSP_RandomState_NormalFloat_00bf0df0, self, {a1, a2}); }
}
}
