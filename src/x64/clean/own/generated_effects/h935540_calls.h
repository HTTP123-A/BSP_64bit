#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h935540_types.h"

namespace game::h935540 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_wreck__d = game::exe::var::text::wreck_d;   // "wreck_%d"
inline float& g_E0CF3C = global<float>(game::exe::var::data::data_E0CF3C);
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
namespace exe {
inline s32 Node_PropagateRootRegistration(Word self, Word a1) { return callVia<s32>(k3_00B6D890, game::exe::fn::ship::initModel, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline u32 ResourceInstance_GetItemCount(Word self) { return callVia<u32>(k3_00B87200, game::exe::fn::files::BSP_ResourceInstance_GetItemCount, self); }
inline Object_6* ResourceInstance_GetItem(Word self, Word a1) { return callVia<Object_6*>(k3_00B87260, game::exe::fn::files::BSP_ResourceInstance_GetItem, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_5* GameSettings_GetSingleton(Word self) { return callVia<Object_5*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 GameDynamicsList_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00447510, game::exe::fn::other::BSP_GameDynamicsList_Add, self, {a1, a2}); }
inline s32 Matrix_SetRotationFromEuler(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00467050, game::exe::fn::matrix::setRotationFromEuler, self, {a1, a2, a3}); }
inline s32 GameResource_Type54Token() { return callVia<s32>(k3_006F9A80, game::exe::fn::files::BSP_GameResource_Type54Token, 0); }
}
}
