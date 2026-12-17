#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h551440_types.h"

namespace game::h551440 {
constexpr u32 kText_Allied = game::exe::var::text::Allied;   // "Allied"
constexpr u32 kText_Capture1 = game::exe::var::text::Capture1;   // "Capture1"
constexpr u32 kText_Capture2 = game::exe::var::text::Capture2;   // "Capture2"
constexpr u32 kText_Capture3 = game::exe::var::text::Capture3;   // "Capture3"
constexpr u32 kText_Capture4 = game::exe::var::text::Capture4;   // "Capture4"
constexpr u32 kText_Competitive = game::exe::var::text::Competitive;   // "Competitive"
constexpr u32 kText_Duel = game::exe::var::text::Duel;   // "Duel"
constexpr u32 kText_Escort = game::exe::var::text::Escort;   // "Escort"
constexpr u32 kText_From = game::exe::var::text::From;   // "From"
constexpr u32 kText_Japanese = game::exe::var::text::Japanese;   // "Japanese"
constexpr u32 kText_Pair_02d = game::exe::var::text::Pair_02d;   // "Pair%02d"
constexpr u32 kText_Siege = game::exe::var::text::Siege;   // "Siege"
constexpr u32 kText_To = game::exe::var::text::To;   // "To"
namespace exe {
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 IdleCameraShot_Destroy(Word self) { return callVia<s32>(k3_00550390, game::exe::fn::camera::BSP_IdleCameraShot_Destroy, self); }
inline s32 IdleCameraShotVector_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00550E70, game::exe::fn::camera::BSP_IdleCameraShotVector_Erase, self, {a1, a2, a3, a4, a5}); }
inline s32 IdleCameraShotVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_00551390, game::exe::fn::camera::BSP_IdleCameraShotVector_PushBack, self, {a1}); }
inline Object_12* SceneProperty_GetStringValue(Word self) { return callVia<Object_12*>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
