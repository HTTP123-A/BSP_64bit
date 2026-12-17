// xeffects879240e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects879240e_types.h"

namespace game::xeffects879240e {
constexpr u32 kFunction_PointerSlot_ConstructNull = game::exe::fn::other::BSP_PointerSlot_ConstructNull_004ba0d0;
constexpr u32 kFunction_PointerSlot_ConstructNull_ = game::exe::fn::other::BSP_PointerSlot_ConstructNull_0054d440;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_004c3810;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy_ = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_00524180;
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline Ref<Object_19>& g_E188A8 = global<Ref<Object_19>>(game::exe::var::theGame);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 copy_native_damageable_fake_effect_rows(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00878820, game::exe::fn::other::copy_native_damageable_fake_effect_rows_00878820, 0, {a1, a2, a3}); }
inline s32 copy_backward_native_damageable_fake_effect_rows(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008788D0, game::exe::fn::other::copy_backward_native_damageable_fake_effect_rows, 0, {a1, a2, a3}); }
inline s32 DamageableClass_DestroyEffectVector(Word self) { return callVia<s32>(k3_00879240, game::exe::fn::other::BSP_DamageableClass_DestroyEffectVector, self); }
inline s32 DamageableClass_ReleaseOwnerRows(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0087AB30, game::exe::fn::other::BSP_DamageableClass_ReleaseOwnerRows, self, edx_, {a1, a2}); }
inline s32 uninitialized_fill_native_damageable_fake_effect_rows(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0087AB80, game::exe::fn::app::uninitialized_fill_native_damageable_fake_effect, self, edx_, {a1, a2, a3, a4}); }
inline bool PowerupModifier_MatchesMessage68(Word self, Word a1) { return callVia<bool>(k3_008E3570, game::exe::fn::other::BSP_PowerupModifier_MatchesMessage68, self, {a1}); }
inline s32 PowerupModifier_Construct(Word self) { return callVia<s32>(k3_008E6AC0, game::exe::fn::other::BSP_PowerupModifier_Construct, self); }
inline s32 PowerupModifier_InitFromMessage68(Word self, Word a1) { return callVia<s32>(k3_008E6B10, game::exe::fn::app::BSP_PowerupModifier_InitFromMessage68, self, {a1}); }
inline s32 PowerUpManager_ExpireModifier(Word self, Word a1) { return callVia<s32>(k3_008E8C30, game::exe::fn::mission::expireModifier, self, {a1}); }
inline s32 STL_List_PushBack(Word self, Word a1) { return callVia<s32>(k3_008E9680, game::exe::fn::other::STL_List_PushBack_008E9680, self, {a1}); }
}
}
