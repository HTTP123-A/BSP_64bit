#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h551440_types.h"

namespace game::h551440 {
constexpr u32 kText_Allied = 0xCEE454;   // "Allied"
constexpr u32 kText_Capture1 = 0xCEE480;   // "Capture1"
constexpr u32 kText_Capture2 = 0xCEE474;   // "Capture2"
constexpr u32 kText_Capture3 = 0xCEE468;   // "Capture3"
constexpr u32 kText_Capture4 = 0xCEE45C;   // "Capture4"
constexpr u32 kText_Competitive = 0xCE73A0;   // "Competitive"
constexpr u32 kText_Duel = 0xCE73BC;   // "Duel"
constexpr u32 kText_Escort = 0xCE73B4;   // "Escort"
constexpr u32 kText_From = 0xCEE440;   // "From"
constexpr u32 kText_Japanese = 0xCEE430;   // "Japanese"
constexpr u32 kText_Pair_02d = 0xCEE448;   // "Pair%02d"
constexpr u32 kText_Siege = 0xCE73AC;   // "Siege"
constexpr u32 kText_To = 0xCEE43C;   // "To"
namespace exe {
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 IdleCameraShot_Destroy(Word self) { return call<s32>(0x550390, self); }
inline s32 IdleCameraShotVector_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00550E70, 0x550E70, self, {a1, a2, a3, a4, a5}); }
inline s32 IdleCameraShotVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_00551390, 0x551390, self, {a1}); }
inline Object_12* SceneProperty_GetStringValue(Word self) { return callVia<Object_12*>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
