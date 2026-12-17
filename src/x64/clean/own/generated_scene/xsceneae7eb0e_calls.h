// xsceneae7eb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneae7eb0e_types.h"

namespace game::xsceneae7eb0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_TerrainWeakLink = game::exe::var::rdata::rdata_D5D660;   // table of functions
namespace exe {
inline FoliageTypeRecordVector* STL_Allocate18hElements(Word self) { return callVia<FoliageTypeRecordVector*>(k3_00AD5CE0, game::exe::fn::other::STL_Allocate18hElements_00ad5ce0, self); }
inline s32 function_AD83D0() { return callVia<s32>(k3_00AD83D0, game::exe::fn::scene::fn_AD83D0, 0); }
inline s32 FoliageTypeRecordVector_Destroy(Word self) { return callVia<s32>(k3_00AD97D0, game::exe::fn::ocean::BSP_FoliageTypeRecordVector_Destroy, self); }
inline s32 FoliageTypeRecordVector_EraseAll(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AD9880, game::exe::fn::ocean::BSP_FoliageTypeRecordVector_EraseAll, self, edx_, {a1, a2}); }
inline s32 function_ADAC30(Word self) { return callVia<s32>(k3_00ADAC30, game::exe::fn::other::fn_ADAC30, self); }
inline s32 function_ADAC40(Word self) { return callVia<s32>(k3_00ADAC40, game::exe::fn::other::fn_ADAC40, self); }
inline s32 function_AE5DE0(Word self) { return callVia<s32>(k3_00AE5DE0, game::exe::fn::other::fn_AE5DE0, self); }
inline s32 FoliageTypeGroup_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AE7470, game::exe::fn::ocean::BSP_FoliageTypeGroup_CopyConstruct, self, {a1}); }
inline s32 function_AE7A20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AE7A20, game::exe::fn::scene::fn_AE7A20, 0, {a1, a2, a3}); }
inline FoliageTypeRecordVector* function_AE7AE0(Word a1, Word a2, Word a3) { return callVia<FoliageTypeRecordVector*>(k3_00AE7AE0, game::exe::fn::scene::fn_AE7AE0, 0, {a1, a2, a3}); }
inline FoliageTypeRecordVector* function_AE7C00(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<FoliageTypeRecordVector*>(k3_00AE7C00, game::exe::fn::other::fn_AE7C00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AE7C90(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AE7C90, game::exe::fn::other::fn_AE7C90, 0, {a1, a2, a3}); }
inline FoliageTypeRecordVector* function_AE7E40(Word self, Word a1, Word a2, Word a3) { return callVia<FoliageTypeRecordVector*>(k3_00AE7E40, game::exe::fn::scene::fn_AE7E40, self, {a1, a2, a3}); }
inline FoliageTypeRecordVector* function_AE7F10(Word self, Word a1, Word a2, Word a3) { return callVia<FoliageTypeRecordVector*>(k3_00AE7F10, game::exe::fn::other::fn_AE7F10, self, {a1, a2, a3}); }
inline s32 vsub_iter_step_xz(Word self) { return callVia<s32>(k3_00AEB0B0, game::exe::fn::other::vsub_iter_step_xz_00aeb0b0, self); }
inline s32 vsub_iter_step_x(Word self) { return callVia<s32>(k3_00AEB1F0, game::exe::fn::other::vsub_iter_step_x_00aeb1f0, self); }
inline s32 vsub_iter_step_z(Word self) { return callVia<s32>(k3_00AEB310, game::exe::fn::other::vsub_iter_step_z_00aeb310, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline s32 WeakOwner_Construct(Word self) { return callVia<s32>(k3_00925490, game::exe::fn::render::startLinked, self); }
inline s32 WeakOwner_Destroy(Word self) { return callVia<s32>(k3_00925540, game::exe::fn::render::endLinked, self); }
}
}
