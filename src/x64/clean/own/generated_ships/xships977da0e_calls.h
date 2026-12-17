// xships977da0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships977da0e_types.h"

namespace game::xships977da0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::rdata_D1B670;   // table of functions
constexpr u32 kTable_KillSubscription_ = game::exe::var::rdata::rdata_D1B674;   // table of functions
constexpr u32 kTable_ReconSubscription = game::exe::var::rdata::rdata_D1B67C;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kText_base = game::exe::var::text::base;   // "base"
constexpr u32 kText_captureship = game::exe::var::text::captureship;   // "captureship"
constexpr u32 kText_captureshiprange = game::exe::var::text::captureshiprange;   // "captureshiprange"
constexpr u32 kText_nmy = game::exe::var::text::nmy;   // "nmy"
constexpr u32 kText_own = game::exe::var::text::own_D08E60;   // "own"
constexpr u32 kText_supply = game::exe::var::text::supply;   // "supply"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline Object_16* function_96BA00() { return callVia<Object_16*>(k3_0096BA00, game::exe::fn::other::fn_96BA00, 0); }
inline Object_17* function_96BA50() { return callVia<Object_17*>(k3_0096BA50, game::exe::fn::other::fn_96BA50, 0); }
inline s32 MessageWarning_ConstructWithId(Word self, Word a1) { return callVia<s32>(k3_00975AC0, game::exe::fn::mission::makeTextWarning, self, {a1}); }
inline s32 WarningManager_Report(Word self, Word a1) { return callVia<s32>(k3_009763E0, game::exe::fn::mission::reportWarning, self, {a1}); }
}
}
