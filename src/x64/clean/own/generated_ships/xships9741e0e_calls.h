// xships9741e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships9741e0e_types.h"

namespace game::xships9741e0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_ReconWarning = game::exe::var::rdata::rdata_D1B290;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kText_identified = game::exe::var::text::identified;   // "identified"
constexpr u32 kText_other = game::exe::var::text::other;   // "other"
constexpr u32 kText_plane = game::exe::var::text::plane_D186CC;   // "plane"
constexpr u32 kText_recon = game::exe::var::text::recon;   // "recon"
constexpr u32 kText_ship = game::exe::var::text::ship_D186D4;   // "ship"
constexpr u32 kText_submarineaircritical = game::exe::var::text::submarineaircritical;   // "submarineaircritical"
constexpr u32 kText_submarineairlow = game::exe::var::text::submarineairlow;   // "submarineairlow"
inline s32* const table_E0B080 = &global<s32>(game::exe::var::mission::partyNames);
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(game::exe::var::theGame);
inline Ref<Object_7>& g_E188D8 = global<Ref<Object_7>>(game::exe::var::playerObject);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
inline u8* STL_UnsignedByteMap_Subscript(Word self, Word a1) { return callVia<u8*>(k3_0077EDF0, game::exe::fn::role::toBeShown, self, {a1}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, game::exe::fn::side::relation, self, edx_); }
inline bool Unit_IsCurrentPlayerUnit(Word self) { return callVia<bool>(k3_00965810, game::exe::fn::other::BSP_Unit_IsCurrentPlayerUnit, self); }
inline s32 EntityWarning_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_00973BA0, game::exe::fn::mission::makeUnitWarning, self, {a1, a2}); }
inline s32 EntityWarning_ConstructWithId(Word self, Word a1, Word a2) { return callVia<s32>(k3_00974150, game::exe::fn::other::BSP_EntityWarning_ConstructWithId, self, {a1, a2}); }
inline s32 WarningManager_Report(Word self, Word a1) { return callVia<s32>(k3_009763E0, game::exe::fn::mission::reportWarning, self, {a1}); }
}
}
