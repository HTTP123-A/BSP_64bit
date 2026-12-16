// xships9741e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships9741e0e_types.h"

namespace game::xships9741e0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_ReconWarning = 0xD1B290;   // table of functions
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_identified = 0xD1B3A4;   // "identified"
constexpr u32 kText_other = 0xD0CFA4;   // "other"
constexpr u32 kText_plane = 0xD186CC;   // "plane"
constexpr u32 kText_recon = 0xCE74A0;   // "recon"
constexpr u32 kText_ship = 0xD186D4;   // "ship"
constexpr u32 kText_submarineaircritical = 0xD1B570;   // "submarineaircritical"
constexpr u32 kText_submarineairlow = 0xD1B560;   // "submarineairlow"
inline s32* const table_E0B080 = &global<s32>(0xE0B080);
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(0xE188A8);
inline Ref<Object_7>& g_E188D8 = global<Ref<Object_7>>(0xE188D8);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, 0x425E10, self, {a1}); }
inline u8* STL_UnsignedByteMap_Subscript(Word self, Word a1) { return call<u8*>(0x77EDF0, self, {a1}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, 0x803CE0, self, edx_); }
inline bool Unit_IsCurrentPlayerUnit(Word self) { return call<bool>(0x965810, self); }
inline s32 EntityWarning_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_00973BA0, 0x973BA0, self, {a1, a2}); }
inline s32 EntityWarning_ConstructWithId(Word self, Word a1, Word a2) { return callVia<s32>(k3_00974150, 0x974150, self, {a1, a2}); }
inline s32 WarningManager_Report(Word self, Word a1) { return call<s32>(0x9763E0, self, {a1}); }
}
}
