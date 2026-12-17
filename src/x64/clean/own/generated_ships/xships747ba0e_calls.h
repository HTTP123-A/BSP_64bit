// xships747ba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships747ba0e_types.h"

namespace game::xships747ba0e {
constexpr u32 kTable_StationaryProp = game::exe::var::rdata::rdata_CFF678;   // table of functions
constexpr u32 kTable_StationaryProp_ = game::exe::var::rdata::rdata_CFF65C;   // table of functions
constexpr u32 kTable_StationaryProp__ = game::exe::var::rdata::rdata_CFF654;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_DamageLevel = game::exe::var::text::DamageLevel;   // "DamageLevel"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(game::exe::var::theGame);
inline s32& g_F87560 = global<s32>(game::exe::var::data::data_F87560);
inline s32& g_F87564 = global<s32>(game::exe::var::data::data_F87564);
namespace exe {
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_C336C0(Word self, Word a1) { return callVia<s32>(k3_00C336C0, game::exe::fn::planes::makePhysicsPose, self, {a1}); }
inline s32 Dyn_World_CreateBody(Word self, Word a1) { return callVia<s32>(k3_00C5D580, game::exe::fn::other::Dyn_World_CreateBody, self, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_19* Entity_GetVisualClassField160(Word self) { return callVia<Object_19*>(k3_00476B90, game::exe::fn::entity::getVisualClassField160, self); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_ScenePropertyBag_Contains, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ModelGroups_SelectVisibleGroup(Word self, Word a1) { return callVia<s32>(k3_00710BB0, game::exe::fn::models::BSP_ModelGroups_SelectVisibleGroup, self, {a1}); }
inline u32 function_7443D0(Word self) { return callVia<u32>(k3_007443D0, game::exe::fn::ships::fn_7443D0, self); }
inline s32 function_745100(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00745100, game::exe::fn::ships::fn_745100, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_747890() { return callVia<s32>(k3_00747890, game::exe::fn::ships::fn_747890, 0); }
inline s32 function_747CC0(Word self, Word a1) { return callVia<s32>(k3_00747CC0, game::exe::fn::ships::fn_747CC0, self, {a1}); }
inline s32 DynShapeDescVector48_PushBack(Word self, Word a1) { return callVia<s32>(k3_00748150, game::exe::fn::other::BSP_DynShapeDescVector48_PushBack, self, {a1}); }
inline s32 function_748990(Word self, Word a1) { return callVia<s32>(k3_00748990, game::exe::fn::other::fn_748990, self, {a1}); }
inline s32 StationaryProp_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_StationaryProp_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_14* UnitGunneryAi_Construct(Word self) { return callVia<Object_14*>(k3_00864580, game::exe::fn::units::gunners, self); }
inline Object_9* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_9*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 SceneNode_Construct(Word self) { return callVia<s32>(k3_00925CE0, game::exe::fn::other::BSP_SceneNode_Construct, self); }
inline s32 SEntity_PushPending(Word self) { return callVia<s32>(k3_00926BE0, game::exe::fn::other::BSP_SEntity_PushPending, self); }
inline s32 PropertyBag_GetSkill(Word self) { return callVia<s32>(k3_00927A80, game::exe::fn::other::BSP_PropertyBag_GetSkill, self); }
inline s32 UnitInstance_InitializeSceneBindings(Word self) { return callVia<s32>(k3_00955420, game::exe::fn::units::initializeScene, self); }
}
}
