// xplanes4a7b50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes4a7b50e_types.h"

namespace game::xplanes4a7b50e {
constexpr u32 kTable_GameClassRegistry = game::exe::var::rdata::rdata_CE6C68;   // table of functions
constexpr u32 kTable_PlanePart = game::exe::var::rdata::rdata_CE6AB0;   // table of functions
constexpr u32 kTable_PlanePartClass = game::exe::var::rdata::rdata_CE6BD4;   // table of functions
constexpr u32 kTable_PlanePart_ = game::exe::var::rdata::rdata_CE6A98;   // table of functions
constexpr u32 kTable_PlanePart__ = game::exe::var::rdata::rdata_CE6A90;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_Party = game::exe::var::planes::nameParty;   // "Party"
constexpr u32 kText_PlanePartClass = game::exe::var::text::PlanePartClass;   // "PlanePartClass"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<SceneEntity>& g_E18680 = global<Ref<SceneEntity>>(game::exe::var::mission::unitStock);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline Ref<NamedClassBase>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<NamedClassBase>*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 Camera_SetNearPlane(Word self, Word a1) { return callVia<s32>(k3_00B6FBF0, game::exe::fn::camera::setValue1D4, self, {a1}); }
inline PlanePart* operator_new(Word a1) { return call<PlanePart*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 SceneEntity_RegisterHiddenStockUnit(Word self, Word a1) { return callVia<s32>(k3_0046BE90, game::exe::fn::mission::addToStock, self, {a1}); }
inline s32 ClassEntity37_DestructBase(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_ClassEntity37_DestructBase, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, game::exe::fn::other::NamedClassBase_Construct_00489E60, self); }
inline s32 NamedClassBase_Destroy(Word self) { return callVia<s32>(k3_00489E80, game::exe::fn::other::NamedClassBase_Destroy_00489E80, self); }
inline s32 ClassEntity37_ConstructBase(Word self) { return callVia<s32>(k3_00489F30, game::exe::fn::ship::createBuoy, self); }
inline Object_10* STL_ClassKeyTree_AllocateNode() { return callVia<Object_10*>(k3_004A7800, game::exe::fn::other::STL_ClassKeyTree_AllocateNode_004a7800, 0); }
inline PlanePart* PlanePart_Construct(Word self, Word a1) { return callVia<PlanePart*>(k3_004A7B50, game::exe::fn::planes::BSP_PlanePart_Construct, self, {a1}); }
inline s32 function_4A85E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004A85E0, game::exe::fn::shared::fn_4A85E0, self, {a1, a2, a3, a4, a5}); }
inline Ref<NamedClassBase>* function_4A95F0(Word self, Word a1) { return callVia<Ref<NamedClassBase>*>(k3_004A95F0, game::exe::fn::other::fn_4A95F0, self, {a1}); }
inline s32 GameClassRegistry_GetSingleton(Word self) { return callVia<s32>(k3_004A9890, game::exe::fn::app::BSP_GameClassRegistry_GetSingleton, self); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Object_18* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_18*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 VehicleClass_MarkPartyRequired(Word self, Word edx_) { return callRegistersVia<s32>(k3_0095BA60, game::exe::fn::mission::needUnitClass, self, edx_); }
}
}
