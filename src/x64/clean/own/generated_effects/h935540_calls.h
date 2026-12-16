#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h935540_types.h"

namespace game::h935540 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_wreck__d = 0xD1964C;   // "wreck_%d"
inline float& g_E0CF3C = global<float>(0xE0CF3C);
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
namespace exe {
inline s32 Node_PropagateRootRegistration(Word self, Word a1) { return call<s32>(0xB6D890, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline u32 ResourceInstance_GetItemCount(Word self) { return call<u32>(0xB87200, self); }
inline Object_6* ResourceInstance_GetItem(Word self, Word a1) { return callVia<Object_6*>(k3_00B87260, 0xB87260, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_5* GameSettings_GetSingleton(Word self) { return call<Object_5*>(0x424C40, self); }
inline s32 GameDynamicsList_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00447510, 0x447510, self, {a1, a2}); }
inline s32 Matrix_SetRotationFromEuler(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x467050, self, {a1, a2, a3}); }
inline s32 GameResource_Type54Token() { return call<s32>(0x6F9A80, 0); }
}
}
