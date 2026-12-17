// xeffects904470e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects904470e_types.h"

namespace game::xeffects904470e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 SpatialIndex_QuerySphere(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0098C630, game::exe::fn::other::BSP_SpatialIndex_QuerySphere, self, {a1, a2, a3, a4}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline Object_16* function_C31DC0(Word self) { return callVia<Object_16*>(k3_00C31DC0, game::exe::fn::hullBody::firstShape, self); }
inline s32 function_C31F90(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C31F90, game::exe::fn::ship::sprayAbove, self, {a1, a2}); }
inline float Dyn_Body_GetMass(Word self) { return callFloatVia(k3_00C31FC0, game::exe::fn::other::Dyn_Body_GetMass, self); }
inline Dyn* Object_FieldAt8Accessor(Word self) { return callVia<Dyn*>(k3_00C32000, game::exe::fn::object::fieldAt8Accessor, self); }
inline s32 Dyn_Transform_Expand3x4To4x4(Word self, Word a1) { return callVia<s32>(k3_00C33650, game::exe::fn::other::Dyn_Transform_Expand3x4To4x4, self, {a1}); }
inline s32 function_C47F60(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::hullBody::removeGroups, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline Object_15* GameSettings_GetSingleton(Word self) { return callVia<Object_15*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline s32 HitRecord_SetShot(Word self, Word a1) { return callVia<s32>(k3_00470350, game::exe::fn::hit::setShot, self, {a1}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline s32 EntityDetachAndKill(Word self) { return callVia<s32>(k3_00929D70, game::exe::fn::other::BSP_EntityDetachAndKill, self); }
inline s32 HullSurfaceSpray(Word self) { return callVia<s32>(k3_0092A6D0, game::exe::fn::render::BSP_HullSurfaceSpray, self); }
inline s32 HullSideSpray(Word self) { return callVia<s32>(k3_0092A8C0, game::exe::fn::ships::BSP_HullSideSpray, self); }
inline Bad_alloc_std* function_92C0C0(Word self) { return callVia<Bad_alloc_std*>(k3_0092C0C0, game::exe::fn::other::fn_92C0C0, self); }
inline Object_19* function_92C7B0(Word self) { return callVia<Object_19*>(k3_0092C7B0, game::exe::fn::effects::fn_92C7B0, self); }
inline s32 function_92C870(Word self) { return callVia<s32>(k3_0092C870, game::exe::fn::other::fn_92C870, self); }
inline s32 function_92CAD0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092CAD0, game::exe::fn::effects::fn_92CAD0, 0, {a1, a2, a3}); }
inline s32 function_92E1B0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0092E1B0, game::exe::fn::effects::fn_92E1B0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_92E540(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0092E540, game::exe::fn::effects::fn_92E540, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_92F080(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092F080, game::exe::fn::effects::fn_92F080, 0, {a1, a2, a3}); }
inline s32 function_92F720(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092F720, game::exe::fn::other::fn_92F720, 0, {a1, a2, a3}); }
inline s32 function_92F900(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092F900, game::exe::fn::other::fn_92F900, self, {a1, a2, a3}); }
inline s32 function_92FBF0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092FBF0, game::exe::fn::effects::fn_92FBF0, self, {a1, a2, a3}); }
inline s32 function_92FF50(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092FF50, game::exe::fn::other::fn_92FF50, self, {a1, a2, a3}); }
inline s32 function_92FFC0(Word self) { return callVia<s32>(k3_0092FFC0, game::exe::fn::effects::fn_92FFC0, self); }
inline s32 function_930230() { return callVia<s32>(k3_00930230, game::exe::fn::effects::fn_930230, 0); }
inline s32 function_930310() { return callVia<s32>(k3_00930310, game::exe::fn::effects::fn_930310, 0); }
inline bool vector20_buy(Word self, Word a1) { return callVia<bool>(k3_00930570, game::exe::fn::other::vector20_buy_00930570, self, {a1}); }
inline Object_19* function_930DD0(Word self, Word a1) { return callVia<Object_19*>(k3_00930DD0, game::exe::fn::effects::fn_930DD0, self, {a1}); }
inline Object_19* vector20_assign(Word self, Word a1) { return callVia<Object_19*>(k3_00931070, game::exe::fn::other::vector20_assign_00931070, self, {a1}); }
inline s32 function_931760(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00931760, game::exe::fn::ships::fn_931760, self, edx_, {a1, a2}); }
inline s32 function_931B40(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00931B40, game::exe::fn::effects::fn_931B40, 0, {a1, a2, a3}); }
inline s32 uninit_fill_n_vectors(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00931C10, game::exe::fn::app::uninit_fill_n_vectors_00931c10, self, edx_, {a1, a2, a3, a4}); }
inline Object_19* uninit_swap_move_vectors(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_19*>(k3_00931DE0, game::exe::fn::app::uninit_swap_move_vectors_00931de0, self, edx_, {a1, a2, a3, a4}); }
inline Object_19* function_932150(Word self, Word a1, Word a2, Word a3) { return callVia<Object_19*>(k3_00932150, game::exe::fn::effects::fn_932150, self, {a1, a2, a3}); }
inline Object_19* function_932200(Word self, Word a1, Word a2, Word a3) { return callVia<Object_19*>(k3_00932200, game::exe::fn::other::fn_932200, self, {a1, a2, a3}); }
inline s32 function_932230(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00932230, game::exe::fn::effects::fn_932230, 0, {a1, a2, a3}); }
inline s32 UnitInstance_SpawnSinkingWreckDebris(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00935540, game::exe::fn::ships::BSP_UnitInstance_SpawnSinkingWreckDebris, self, edx_, {a1, a2, a3, a4}); }
}
}
