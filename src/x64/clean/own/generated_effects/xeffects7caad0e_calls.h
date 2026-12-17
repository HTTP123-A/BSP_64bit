// xeffects7caad0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects7caad0e_types.h"

namespace game::xeffects7caad0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_EffectVector = game::exe::var::rdata::rdata_D05AB8;   // table of functions
constexpr u32 kText_Sound = game::exe::var::text::Sound;   // "Sound"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(game::exe::var::theGame);
namespace exe {
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return callVia<s32>(k3_0042AC60, game::exe::fn::math::stepTowards, self, {a1, a2}); }
inline s32 function_440580(Word self, Word a1) { return callVia<s32>(k3_00440580, game::exe::fn::shared::fn_440580, self, {a1}); }
inline s32 GameDynamicsList_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00447510, game::exe::fn::other::BSP_GameDynamicsList_Add, self, {a1, a2}); }
inline Object_9* Entity_GetVisualClassField160(Word self) { return callVia<Object_9*>(k3_00476B90, game::exe::fn::entity::getVisualClassField160, self); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return callVia<s32>(k3_004845D0, game::exe::fn::effect::keepEffect, self, {a1}); }
inline s32 TMPL_RefPtr_Reset(Word self, Word a1) { return callVia<s32>(k3_004C2C40, game::exe::fn::other::TMPL_RefPtr_Reset_004c2c40, self, {a1}); }
inline s32 RetainedReference_AssignFromSlot(Word self, Word a1) { return callVia<s32>(k3_006FBEB0, game::exe::fn::other::BSP_RetainedReference_AssignFromSlot, self, {a1}); }
inline s32 PlaneEngineEffectRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_007C34B0, game::exe::fn::planes::BSP_PlaneEngineEffectRecord_CopyConstruct, self, {a1}); }
inline s32 PlaneEngineEffectVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_007C9170, game::exe::fn::planes::BSP_PlaneEngineEffectVector_Reserve, self, {a1}); }
inline s32 PlaneEngineEffectVector_DestroyRecords(Word self) { return callVia<s32>(k3_007CCD30, game::exe::fn::planes::BSP_PlaneEngineEffectVector_DestroyRecords, self); }
inline s32 function_7DDF80(Word self, Word a1) { return callVia<s32>(k3_007DDF80, game::exe::fn::effects::fn_7DDF80, self, {a1}); }
inline s32 PlaneSoundSet_ForEachSlot18(Word self, Word a1, Word a2) { return callVia<s32>(k3_007DE760, game::exe::fn::planes::BSP_PlaneSoundSet_ForEachSlot18, self, {a1, a2}); }
inline s32 EffectHolder_StopEffectC(Word self) { return callVia<s32>(k3_007E1B30, game::exe::fn::other::BSP_EffectHolder_StopEffectC_007e1b30, self); }
inline s32 EffectSlot_SetDefinition(Word self, Word a1) { return callVia<s32>(k3_007E2600, game::exe::fn::app::BSP_EffectSlot_SetDefinition_007e2600, self, {a1}); }
inline s32 EffectHandle_RequestStop(Word self) { return callVia<s32>(k3_00866B70, game::exe::fn::effect::stop, self); }
inline s32 PointEffect_FindOrCreateNamedChild(Word self, Word a1, Word a2) { return callVia<s32>(k3_00866CD0, game::exe::fn::other::BSP_PointEffect_FindOrCreateNamedChild, self, {a1, a2}); }
inline u32 PointEffect_StopChildren(Word self) { return callVia<u32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Ref<PointEffect>* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<PointEffect>*>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
inline float UnitInstance_GetHealth(Word self) { return callFloatVia(k3_00923BE0, game::exe::fn::entity::health, self); }
}
}
