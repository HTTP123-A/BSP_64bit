#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h46b730_types.h"

namespace game::h46b730 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_4322D0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4322D0, self, {a1, a2, a3, a4}); }
inline s32 PointerVector_PushBack(Word self, Word a1) { return call<s32>(0x4323D0, self, {a1}); }
inline s32 STL_inst(Word self, Word a1, Word a2) { return call<s32>(0x468DB0, self, {a1, a2}); }
inline Object_15* SceneClassMap_FindNode(Word self, Word a1, Word a2) { return call<Object_15*>(0x468FB0, self, {a1, a2}); }
inline void SceneDatabase_ResolveDeferredReferences(Word self) { callVia<u32>(k3_0046AAB0, 0x46AAB0, self); }
inline s32 Manager21D0_DeleteKind1And2Objects(Word self) { return callVia<s32>(k3_004881F0, 0x4881F0, self); }
inline s32 Game_SetGameMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BC890, 0x4BC890, self, {a1, a2}); }
inline s32 Game_RunExtraFixedStep(Word self) { return callVia<s32>(k3_00874D00, 0x874D00, self); }
inline s32 EntityWorld_FlushActivations(Word self) { return call<s32>(0x903670, self); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, 0x922E20, self, {a1}); }
inline s32 EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<s32>(k3_00925A90, 0x925A90, self, {a1}); }
inline void SEntity_InitAll(Word refreshRecon) { call(0x925F20, refreshRecon); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
