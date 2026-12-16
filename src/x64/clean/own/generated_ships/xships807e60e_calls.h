// xships807e60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships807e60e_types.h"

namespace game::xships807e60e {
constexpr u32 kFunction_SensorEntryList_Destroy = game::exe::fn::other::BSP_SensorEntryList_Destroy;
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 SensorGuiRangeList_Reserve(Word self, Word a1) { return callVia<s32>(k3_00807C60, game::exe::fn::hud::BSP_SensorGuiRangeList_Reserve, self, {a1}); }
inline s32 SensorGuiRangeList_Resize(Word self, Word a1) { return callVia<s32>(k3_00807E60, game::exe::fn::hud::BSP_SensorGuiRangeList_Resize, self, {a1}); }
inline s32 TMPL_RefPtrArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00808100, game::exe::fn::other::TMPL_RefPtrArray_Reserve_00808100, self, {a1}); }
}
}
