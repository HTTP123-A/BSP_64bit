// xeffects904470e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects904470e_types.h"

namespace game::xeffects904470e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 SpatialIndex_QuerySphere(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x98C630, self, {a1, a2, a3, a4}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline Object_16* function_C31DC0(Word self) { return callVia<Object_16*>(k3_00C31DC0, 0xC31DC0, self); }
inline s32 function_C31F90(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C31F90, 0xC31F90, self, {a1, a2}); }
inline float Dyn_Body_GetMass(Word self) { return callFloat(0xC31FC0, self); }
inline Dyn* Object_FieldAt8Accessor(Word self) { return call<Dyn*>(0xC32000, self); }
inline s32 Dyn_Transform_Expand3x4To4x4(Word self, Word a1) { return callVia<s32>(k3_00C33650, 0xC33650, self, {a1}); }
inline s32 function_C47F60(Word self, Word edi_, Word a1) { return callWith<s32>(0xC47F60, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline Object_15* GameSettings_GetSingleton(Word self) { return call<Object_15*>(0x424C40, self); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return call<SpatialIndex*>(0x42E630, self); }
inline s32 HitRecord_SetShot(Word self, Word a1) { return call<s32>(0x470350, self, {a1}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline s32 EntityDetachAndKill(Word self) { return callVia<s32>(k3_00929D70, 0x929D70, self); }
inline s32 HullSurfaceSpray(Word self) { return call<s32>(0x92A6D0, self); }
inline s32 HullSideSpray(Word self) { return call<s32>(0x92A8C0, self); }
inline Bad_alloc_std* function_92C0C0(Word self) { return call<Bad_alloc_std*>(0x92C0C0, self); }
inline Object_19* function_92C7B0(Word self) { return call<Object_19*>(0x92C7B0, self); }
inline s32 function_92C870(Word self) { return call<s32>(0x92C870, self); }
inline s32 function_92CAD0(Word a1, Word a2, Word a3) { return call<s32>(0x92CAD0, 0, {a1, a2, a3}); }
inline s32 function_92E1B0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x92E1B0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_92E540(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x92E540, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_92F080(Word a1, Word a2, Word a3) { return call<s32>(0x92F080, 0, {a1, a2, a3}); }
inline s32 function_92F720(Word a1, Word a2, Word a3) { return call<s32>(0x92F720, 0, {a1, a2, a3}); }
inline s32 function_92F900(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x92F900, self, {a1, a2, a3}); }
inline s32 function_92FBF0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x92FBF0, self, {a1, a2, a3}); }
inline s32 function_92FF50(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x92FF50, self, {a1, a2, a3}); }
inline s32 function_92FFC0(Word self) { return call<s32>(0x92FFC0, self); }
inline s32 function_930230() { return callVia<s32>(k3_00930230, 0x930230, 0); }
inline s32 function_930310() { return callVia<s32>(k3_00930310, 0x930310, 0); }
inline bool vector20_buy(Word self, Word a1) { return callVia<bool>(k3_00930570, 0x930570, self, {a1}); }
inline Object_19* function_930DD0(Word self, Word a1) { return callVia<Object_19*>(k3_00930DD0, 0x930DD0, self, {a1}); }
inline Object_19* vector20_assign(Word self, Word a1) { return callVia<Object_19*>(k3_00931070, 0x931070, self, {a1}); }
inline s32 function_931760(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x931760, self, edx_, {a1, a2}); }
inline s32 function_931B40(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00931B40, 0x931B40, 0, {a1, a2, a3}); }
inline s32 uninit_fill_n_vectors(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x931C10, self, edx_, {a1, a2, a3, a4}); }
inline Object_19* uninit_swap_move_vectors(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Object_19*>(0x931DE0, self, edx_, {a1, a2, a3, a4}); }
inline Object_19* function_932150(Word self, Word a1, Word a2, Word a3) { return callVia<Object_19*>(k3_00932150, 0x932150, self, {a1, a2, a3}); }
inline Object_19* function_932200(Word self, Word a1, Word a2, Word a3) { return call<Object_19*>(0x932200, self, {a1, a2, a3}); }
inline s32 function_932230(Word a1, Word a2, Word a3) { return call<s32>(0x932230, 0, {a1, a2, a3}); }
inline s32 UnitInstance_SpawnSinkingWreckDebris(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x935540, self, edx_, {a1, a2, a3, a4}); }
}
}
