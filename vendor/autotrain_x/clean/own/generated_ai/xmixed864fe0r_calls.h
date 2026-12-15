// xmixed864fe0r_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmixed864fe0r_types.h"

namespace game::xmixed864fe0r {
constexpr u32 kFunction_TMPL_Pair8_ConstructZero = 0x861920;
inline s32* const table_E19BF8 = &global<s32>(0xE19BF8);
namespace exe {
inline s32 vector_constructor_iterator(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x403560, 0, {a1, a2, a3, a4}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 function_42EDD0(Word self, Word a1) { return call<s32>(0x42EDD0, self, {a1}); }
inline s32 function_42EE00(Word self, Word a1) { return call<s32>(0x42EE00, self, {a1}); }
inline Object_7* GlobalConfig_GetSingleton(Word self) { return call<Object_7*>(0x432650, self); }
inline Entity* CommandTarget_ResolveObject(Word self) { return call<Entity*>(0x521EA0, self); }
inline bool Gun_IsTorpedoClassLauncher(Word self) { return call<bool>(0x5459E0, self); }
inline s32 function_63BCD0(Word self) { return call<s32>(0x63BCD0, self); }
inline CommandTarget* WeaponDirector_NewestCommandTarget(Word self) { return call<CommandTarget*>(0x71EBF0, self); }
inline s32 Gun_SetBotFireTarget(Word self, Word a1, Word a2) { return call<s32>(0x727F10, self, {a1, a2}); }
inline s32 Gun_ClearBotFireTarget(Word self) { return call<s32>(0x728000, self); }
inline float Gun_MinimumAirEngagementRange(Word self) { return callFloat(0x729B90, self); }
inline bool Gun_BotSlotAcceptsTarget(Word self, Word a1) { return call<bool>(0x729BC0, self, {a1}); }
inline Object_11* Recon_EnsureSlot(Word self) { return call<Object_11*>(0x8053C0, self); }
inline s32 function_862110(Word self) { return call<s32>(0x862110, self); }
inline bool Entity_UnitAiSuppressesGunnery(Word self) { return call<bool>(0x862440, self); }
inline s32 UnitGunneryDirectorBridge_Apply(Word self, Word a1) { return call<s32>(0x8624C0, self, {a1}); }
inline s32 UnitGunneryVisibility_Age(Word self, Word a1) { return call<s32>(0x862C30, self, {a1}); }
inline s32 GunneryTargetRecord_Update(Word self) { return call<s32>(0x862CD0, self); }
inline u8 UnitGunneryAi_ScoreCandidate(Word self, Word a1, Word a2, Word a3) { return call<u8>(0x863990, self, {a1, a2, a3}); }
inline s32 STL_Tree_Erase(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x863BF0, self, {a1, a2, a3}); }
inline s32 UnitGunneryAi_AddGunToTargetRecord(Word self, Word a1, Word a2) { return call<s32>(0x864CA0, self, {a1, a2}); }
inline u8 UnitGunneryVisibility_Test(Word self, Word a1) { return call<u8>(0x864D90, self, {a1}); }
}
}
