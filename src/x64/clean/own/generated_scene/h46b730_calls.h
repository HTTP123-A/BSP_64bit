#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h46b730_types.h"

namespace game::h46b730 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4322D0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004322D0, game::exe::fn::other::fn_4322D0, self, {a1, a2, a3, a4}); }
inline s32 PointerVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_004323D0, game::exe::fn::planes::appendUnit, self, {a1}); }
inline s32 STL_inst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00468DB0, game::exe::fn::other::STL_inst_00468db0, self, {a1, a2}); }
inline Object_15* SceneClassMap_FindNode(Word self, Word a1, Word a2) { return callVia<Object_15*>(k3_00468FB0, game::exe::fn::other::BSP_SceneClassMap_FindNode, self, {a1, a2}); }
inline void SceneDatabase_ResolveDeferredReferences(Word self) { callVia<u32>(k3_0046AAB0, game::exe::fn::sceneDatabase::resolveDeferredReferences, self); }
inline s32 Manager21D0_DeleteKind1And2Objects(Word self) { return callVia<s32>(k3_004881F0, game::exe::fn::other::BSP_Manager21D0_DeleteKind1And2Objects, self); }
inline s32 Game_SetGameMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BC890, game::exe::fn::menu::setGameMode, self, {a1, a2}); }
inline s32 Game_RunExtraFixedStep(Word self) { return callVia<s32>(k3_00874D00, game::exe::fn::game::runExtraFixedStep, self); }
inline s32 EntityWorld_FlushActivations(Word self) { return callVia<s32>(k3_00903670, game::exe::fn::mission::applyActivations, self); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, game::exe::fn::bag::keep, self, {a1}); }
inline s32 EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<s32>(k3_00925A90, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, self, {a1}); }
inline void SEntity_InitAll(Word refreshRecon) { callVia<u32>(k3_00925F20, game::exe::fn::sEntity::initAll, refreshRecon); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
