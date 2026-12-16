// xai862820e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai862820e_types.h"

namespace game::xai862820e {
constexpr u32 kTable_CG = 0xD0D31C;   // table of functions
constexpr u32 kTable_UnitGunneryAi = 0xD0D324;   // table of functions
constexpr u32 kTable_UnitGunneryAi_ = 0xD0D32C;   // table of functions
constexpr u32 kTable_UnitGunneryAi__ = 0xD0D360;   // table of functions
constexpr u32 kTable_UnitGunneryAi___ = 0xD0D348;   // table of functions
constexpr u32 kTable_Vt00D0D314 = 0xD0D314;   // table of functions
inline s32* const table_E0A4F8 = &global<s32>(0xE0A4F8);
inline s32* const table_E0A510 = &global<s32>(0xE0A510);
inline s32* const table_E0A520 = &global<s32>(0xE0A520);
inline s32* const table_E0A528 = &global<s32>(0xE0A528);
inline s32* const table_E19BF8 = &global<s32>(0xE19BF8);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 Gun_ClearBotFireTarget(Word self) { return call<s32>(0x728000, self); }
inline s32 TickSubnodeOwner_DestructBase(Word self) { return callVia<s32>(k3_007293D0, 0x7293D0, self); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return call<s32>(0x72BBD0, self, {a1}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline bool Entity_IsAboveDepthChargeDepth(Word self) { return call<bool>(0x852820, self); }
inline s32 function_862110(Word self) { return call<s32>(0x862110, self); }
inline s32 UnitGunneryDirectorBridge_Apply(Word self, Word a1) { return callVia<s32>(k3_008624C0, 0x8624C0, self, {a1}); }
inline bool UnitGunneryAi_CategoryAcceptsTarget(Word self, Word a1, Word a2) { return call<bool>(0x8633D0, self, {a1, a2}); }
inline Object_17* function_863570() { return call<Object_17*>(0x863570, 0); }
inline s32 STL_Tree_Erase(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x863BF0, self, {a1, a2, a3}); }
inline s32 function_864090(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x864090, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_ConstructN(Word self, Word eax_, Word a1, Word a2) { return callWith<s32>(0x864220, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 UnitGunneryAi_Destruct(Word self) { return callVia<s32>(k3_00864380, 0x864380, self); }
}
}
