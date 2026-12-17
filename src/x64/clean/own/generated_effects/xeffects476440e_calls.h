// xeffects476440e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects476440e_types.h"

namespace game::xeffects476440e {
constexpr u32 kTable_CloudClass = game::exe::var::rdata::rdata_CE5FB4;   // table of functions
constexpr u32 kTable_CloudClassRegistry = game::exe::var::rdata::rdata_CE60FC;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_CloudClass = game::exe::var::text::CloudClass;   // "CloudClass"
constexpr u32 kText_cloudclass = game::exe::var::text::cloudclass;   // "cloudclass"
inline s32& g_E186A0 = global<s32>(game::exe::var::data::data_E186A0);
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(game::exe::var::theGame);
namespace exe {
inline Ref<NamedClassBase>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<NamedClassBase>*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline CloudInstance* CloudManager_CreateInstance(Word self, Word a1) { return callVia<CloudInstance*>(k3_00BBD770, game::exe::fn::ocean::BSP_CloudManager_CreateInstance, self, {a1}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return callVia<CloudManager*>(k3_00BBDDF0, game::exe::fn::ocean::BSP_Atmosphere_GetCloudManager, self); }
inline s32 CloudInstance_InvalidateLighting(Word self, Word a1) { return callVia<s32>(k3_00BBE760, game::exe::fn::render::BSP_CloudInstance_InvalidateLighting, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Node_OrFlagsRecursive(Word self, Word a1) { return callVia<s32>(k3_00475E60, game::exe::fn::node::setFlags, self, {a1}); }
inline s32 CloudParticleArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00476550, game::exe::fn::ocean::BSP_CloudParticleArray_Reserve, self, {a1}); }
inline s32 function_476770(Word self) { return callVia<s32>(k3_00476770, game::exe::fn::other::fn_476770, self); }
inline Object_26* function_476FA0() { return callVia<Object_26*>(k3_00476FA0, game::exe::fn::other::fn_476FA0, 0); }
inline s32 function_478F50(Word self, Word a1) { return callVia<s32>(k3_00478F50, game::exe::fn::other::fn_478F50, self, {a1}); }
inline s32 function_4792F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004792F0, game::exe::fn::other::fn_4792F0, self, {a1, a2, a3, a4, a5}); }
inline Ref<NamedClassBase>* CloudClassRegistry_Index(Word self, Word a1) { return callVia<Ref<NamedClassBase>*>(k3_00479600, game::exe::fn::ocean::BSP_CloudClassRegistry_Index, self, {a1}); }
inline Object_29* CloudClassRegistry_GetSingleton(Word self) { return callVia<Object_29*>(k3_004798A0, game::exe::fn::ocean::BSP_CloudClassRegistry_GetSingleton, self); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, game::exe::fn::other::NamedClassBase_Construct_00489E60, self); }
inline s32 NamedClassBase_Destroy(Word self) { return callVia<s32>(k3_00489E80, game::exe::fn::other::NamedClassBase_Destroy_00489E80, self); }
inline Object_9* UnitPartInstance_Construct(Word self, Word a1, Word a2) { return callVia<Object_9*>(k3_007135C0, game::exe::fn::ship::makeModel, self, {a1, a2}); }
inline s32 EntityWriteArchive(Word self, Word a1) { return callVia<s32>(k3_00924D90, game::exe::fn::saved::writeEntity, self, {a1}); }
}
}
