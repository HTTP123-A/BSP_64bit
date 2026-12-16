// xships977da0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships977da0e_types.h"

namespace game::xships977da0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_KillSubscription = 0xD1B670;   // table of functions
constexpr u32 kTable_KillSubscription_ = 0xD1B674;   // table of functions
constexpr u32 kTable_ReconSubscription = 0xD1B67C;   // table of functions
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_base = 0xCFACD8;   // "base"
constexpr u32 kText_captureship = 0xD1B5C4;   // "captureship"
constexpr u32 kText_captureshiprange = 0xD1B5D0;   // "captureshiprange"
constexpr u32 kText_nmy = 0xD1AF14;   // "nmy"
constexpr u32 kText_own = 0xD08E60;   // "own"
constexpr u32 kText_supply = 0xD1B5BC;   // "supply"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, 0x425E10, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline Object_16* function_96BA00() { return call<Object_16*>(0x96BA00, 0); }
inline Object_17* function_96BA50() { return call<Object_17*>(0x96BA50, 0); }
inline s32 MessageWarning_ConstructWithId(Word self, Word a1) { return call<s32>(0x975AC0, self, {a1}); }
inline s32 WarningManager_Report(Word self, Word a1) { return call<s32>(0x9763E0, self, {a1}); }
}
}
