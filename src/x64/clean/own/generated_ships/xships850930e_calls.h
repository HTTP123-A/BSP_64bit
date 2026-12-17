// xships850930e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships850930e_types.h"

namespace game::xships850930e {
constexpr u32 kText_DamageLevel = game::exe::var::text::DamageLevel;   // "DamageLevel"
constexpr u32 kText_XOceanReflect = game::exe::var::text::XOceanReflect;   // "XOceanReflect"
constexpr u32 kText_XStaticShadowFactor = game::exe::var::text::XStaticShadowFactor;   // "XStaticShadowFactor"
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(game::exe::var::theGame);
inline Ref<DecalList>& g_E1AEA0 = global<Ref<DecalList>>(game::exe::var::ship::initModel);
inline Ref<Object_2>& g_F87554 = global<Ref<Object_2>>(game::exe::var::data::data_F87554);
inline s32& g_F87558 = global<s32>(game::exe::var::data::data_F87558);
namespace exe {
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_C336C0(Word self, Word a1) { return callVia<s32>(k3_00C336C0, game::exe::fn::planes::makePhysicsPose, self, {a1}); }
inline s32 Dyn_World_CreateBody(Word self, Word a1) { return callVia<s32>(k3_00C5D580, game::exe::fn::other::Dyn_World_CreateBody, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Node_OrFlagsRecursive(Word self, Word a1) { return callVia<s32>(k3_00475E60, game::exe::fn::node::setFlags, self, {a1}); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_ScenePropertyBag_Contains, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ModelGroups_SelectVisibleGroup(Word self, Word a1) { return callVia<s32>(k3_00710BB0, game::exe::fn::models::BSP_ModelGroups_SelectVisibleGroup, self, {a1}); }
inline ModelGroups* UnitPartInstance_Construct(Word self, Word a1, Word a2) { return callVia<ModelGroups*>(k3_007135C0, game::exe::fn::ship::makeModel, self, {a1, a2}); }
inline s32 SceneNode_ClearFlagsRecursive(Word self, Word a1) { return callVia<s32>(k3_00728340, game::exe::fn::node::clearFlags, self, {a1}); }
inline s32 DecalList_RegisterOwner(Word self) { return callVia<s32>(k3_00740FE0, game::exe::fn::decalList::registerOwner, self); }
inline s32 GeneratedModel_RegisterShadowFactor(Word self, Word edx_) { return callRegistersVia<s32>(k3_00747560, game::exe::fn::generatedModel::registerShadowFactor, self, edx_); }
inline s32 function_747CC0(Word self, Word a1) { return callVia<s32>(k3_00747CC0, game::exe::fn::ships::fn_747CC0, self, {a1}); }
inline s32 DynShapeDescVector48_PushBack(Word self, Word a1) { return callVia<s32>(k3_00748150, game::exe::fn::other::BSP_DynShapeDescVector48_PushBack, self, {a1}); }
inline s32 function_84EE80(Word self) { return callVia<s32>(k3_0084EE80, game::exe::fn::other::fn_84EE80, self); }
inline Object_17* Stationary_GetPartScene(Word self) { return callVia<Object_17*>(k3_0084EFE0, game::exe::fn::other::BSP_Stationary_GetPartScene_0084efe0, self); }
inline s32 function_8501D0(Word self, Word a1) { return callVia<s32>(k3_008501D0, game::exe::fn::other::fn_8501D0, self, {a1}); }
inline Object_11* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_11*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, game::exe::fn::physics::wakeThing, self); }
}
}
