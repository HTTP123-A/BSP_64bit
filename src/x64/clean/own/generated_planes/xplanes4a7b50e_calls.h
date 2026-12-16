// xplanes4a7b50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes4a7b50e_types.h"

namespace game::xplanes4a7b50e {
constexpr u32 kTable_GameClassRegistry = 0xCE6C68;   // table of functions
constexpr u32 kTable_PlanePart = 0xCE6AB0;   // table of functions
constexpr u32 kTable_PlanePartClass = 0xCE6BD4;   // table of functions
constexpr u32 kTable_PlanePart_ = 0xCE6A98;   // table of functions
constexpr u32 kTable_PlanePart__ = 0xCE6A90;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_Party = 0xCE5804;   // "Party"
constexpr u32 kText_PlanePartClass = 0xCE6C6C;   // "PlanePartClass"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<SceneEntity>& g_E18680 = global<Ref<SceneEntity>>(0xE18680);
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline Ref<NamedClassBase>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<NamedClassBase>*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline s32 Camera_SetNearPlane(Word self, Word a1) { return call<s32>(0xB6FBF0, self, {a1}); }
inline PlanePart* operator_new(Word a1) { return call<PlanePart*>(0xBF55BE, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 SceneEntity_RegisterHiddenStockUnit(Word self, Word a1) { return callVia<s32>(k3_0046BE90, 0x46BE90, self, {a1}); }
inline s32 ClassEntity37_DestructBase(Word self, Word ebx_) { return callWith<s32>(0x487380, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, 0x489E60, self); }
inline s32 NamedClassBase_Destroy(Word self) { return callVia<s32>(k3_00489E80, 0x489E80, self); }
inline s32 ClassEntity37_ConstructBase(Word self) { return call<s32>(0x489F30, self); }
inline Object_10* STL_ClassKeyTree_AllocateNode() { return call<Object_10*>(0x4A7800, 0); }
inline PlanePart* PlanePart_Construct(Word self, Word a1) { return callVia<PlanePart*>(k3_004A7B50, 0x4A7B50, self, {a1}); }
inline s32 function_4A85E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4A85E0, self, {a1, a2, a3, a4, a5}); }
inline Ref<NamedClassBase>* function_4A95F0(Word self, Word a1) { return call<Ref<NamedClassBase>*>(0x4A95F0, self, {a1}); }
inline s32 GameClassRegistry_GetSingleton(Word self) { return call<s32>(0x4A9890, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline Object_18* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_18*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 VehicleClass_MarkPartyRequired(Word self, Word edx_) { return callRegistersVia<s32>(k3_0095BA60, 0x95BA60, self, edx_); }
}
}
