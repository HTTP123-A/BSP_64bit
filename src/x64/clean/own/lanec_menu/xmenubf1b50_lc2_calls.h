// xmenubf1b50_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenubf1b50_lc2_types.h"

namespace game::xmenubf1b50_lc2 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_GetCurrentThreadId = 0xCE223C;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_Empty_error_message = 0xD68E1C;   // "Empty error message"
constexpr u32 kText_because = 0xD68E30;   // " because:\n"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 ErrorContextMap_FindThread(Word self, Word a1, Word a2) { return call<s32>(0xBF19E0, self, {a1, a2}); }
inline u8 function_BF924E(Word a1) { return call<u8>(0xBF924E, 0, {a1}); }
inline s32 function_BF9611(Word a1) { return call<s32>(0xBF9611, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Object_9* NativeString_Concat(Word self, Word a1, Word a2) { return call<Object_9*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
}
}
