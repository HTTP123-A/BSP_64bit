// xai862820e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai862820e_types.h"

namespace game::xai862820e {
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_D0D31C;   // table of functions
constexpr u32 kTable_UnitGunneryAi = game::exe::var::rdata::rdata_D0D324;   // table of functions
constexpr u32 kTable_UnitGunneryAi_ = game::exe::var::rdata::rdata_D0D32C;   // table of functions
constexpr u32 kTable_UnitGunneryAi__ = game::exe::var::rdata::rdata_D0D360;   // table of functions
constexpr u32 kTable_UnitGunneryAi___ = game::exe::var::rdata::rdata_D0D348;   // table of functions
constexpr u32 kTable_Vt00D0D314 = game::exe::var::rdata::rdata_D0D314;   // table of functions
inline s32* const table_E0A4F8 = &global<s32>(game::exe::var::categories::artillery);
inline s32* const table_E0A510 = &global<s32>(game::exe::var::categories::antiAir);
inline s32* const table_E0A520 = &global<s32>(game::exe::var::categories::torpedoes);
inline s32* const table_E0A528 = &global<s32>(game::exe::var::categories::depthCharges);
inline s32* const table_E19BF8 = &global<s32>(game::exe::var::targetRanks);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline s32 Gun_ClearBotFireTarget(Word self) { return callVia<s32>(k3_00728000, game::exe::fn::gun::forgetTarget, self); }
inline s32 TickSubnodeOwner_DestructBase(Word self) { return callVia<s32>(k3_007293D0, game::exe::fn::other::BSP_TickSubnodeOwner_DestructBase, self); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0072BBD0, game::exe::fn::weapons::BSP_GunBot_ConstructBase, self, {a1}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline bool Entity_IsAboveDepthChargeDepth(Word self) { return callVia<bool>(k3_00852820, game::exe::fn::entity::isAtTorpedoDepth, self); }
inline s32 function_862110(Word self) { return callVia<s32>(k3_00862110, game::exe::fn::other::fn_862110, self); }
inline s32 UnitGunneryDirectorBridge_Apply(Word self, Word a1) { return callVia<s32>(k3_008624C0, game::exe::fn::weapons::BSP_UnitGunneryDirectorBridge_Apply, self, {a1}); }
inline bool UnitGunneryAi_CategoryAcceptsTarget(Word self, Word a1, Word a2) { return callVia<bool>(k3_008633D0, game::exe::fn::weapons::BSP_UnitGunneryAi_CategoryAcceptsTarget, self, {a1, a2}); }
inline Object_17* function_863570() { return callVia<Object_17*>(k3_00863570, game::exe::fn::other::fn_863570, 0); }
inline s32 STL_Tree_Erase(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00863BF0, game::exe::fn::other::STL_Tree_Erase_00863bf0, self, {a1, a2, a3}); }
inline s32 function_864090(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00864090, game::exe::fn::other::fn_864090, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_ConstructN(Word self, Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::STL_Vector_ConstructN_00864220, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 UnitGunneryAi_Destruct(Word self) { return callVia<s32>(k3_00864380, game::exe::fn::weapons::BSP_UnitGunneryAi_Destruct, self); }
}
}
