// xships42dc20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships42dc20e_types.h"

namespace game::xships42dc20e {

namespace exe {
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 ShipCaptainCamera_CopyStateIfSameShip(Word self, Word a1) { return callVia<s32>(k3_0042DF80, game::exe::fn::models::BSP_ShipCaptainCamera_CopyStateIfSameShip, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline Object_8* function_798D70(Word self) { return callVia<Object_8*>(k3_00798D70, game::exe::fn::ships::fn_798D70, self); }
}
}
