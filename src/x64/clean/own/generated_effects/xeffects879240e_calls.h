// xeffects879240e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects879240e_types.h"

namespace game::xeffects879240e {
constexpr u32 kFunction_PointerSlot_ConstructNull = 0x4BA0D0;
constexpr u32 kFunction_PointerSlot_ConstructNull_ = 0x54D440;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = 0x4C3810;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy_ = 0x524180;
inline s32& g_CE221C = global<s32>(0xCE221C);
inline Ref<Object_19>& g_E188A8 = global<Ref<Object_19>>(0xE188A8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 copy_native_damageable_fake_effect_rows(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00878820, 0x878820, 0, {a1, a2, a3}); }
inline s32 copy_backward_native_damageable_fake_effect_rows(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008788D0, 0x8788D0, 0, {a1, a2, a3}); }
inline s32 DamageableClass_DestroyEffectVector(Word self) { return callVia<s32>(k3_00879240, 0x879240, self); }
inline s32 DamageableClass_ReleaseOwnerRows(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0087AB30, 0x87AB30, self, edx_, {a1, a2}); }
inline s32 uninitialized_fill_native_damageable_fake_effect_rows(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x87AB80, self, edx_, {a1, a2, a3, a4}); }
inline bool PowerupModifier_MatchesMessage68(Word self, Word a1) { return callVia<bool>(k3_008E3570, 0x8E3570, self, {a1}); }
inline s32 PowerupModifier_Construct(Word self) { return callVia<s32>(k3_008E6AC0, 0x8E6AC0, self); }
inline s32 PowerupModifier_InitFromMessage68(Word self, Word a1) { return callVia<s32>(k3_008E6B10, 0x8E6B10, self, {a1}); }
inline s32 PowerUpManager_ExpireModifier(Word self, Word a1) { return call<s32>(0x8E8C30, self, {a1}); }
inline s32 STL_List_PushBack(Word self, Word a1) { return call<s32>(0x8E9680, self, {a1}); }
}
}
