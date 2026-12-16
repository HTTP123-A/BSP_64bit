// xmenubf1b50_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenubf1b50_lc2_types.h"

namespace game::xmenubf1b50_lc2 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_GetCurrentThreadId = game::exe::var::import::kernel32_GetCurrentThreadId;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kText_Empty_error_message = game::exe::var::text::Empty_error_message;   // "Empty error message"
constexpr u32 kText_because = game::exe::var::rdata::rdata_D68E30;   // " because:\n"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 ErrorContextMap_FindThread(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BF19E0, game::exe::fn::hud::BSP_ErrorContextMap_FindThread, self, {a1, a2}); }
inline u8 function_BF924E(Word a1) { return call<u8>(game::exe::fn::other::fn_BF924E, 0, {a1}); }
inline s32 function_BF9611(Word a1) { return call<s32>(game::exe::fn::other::fn_BF9611, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_9* NativeString_Concat(Word self, Word a1, Word a2) { return call<Object_9*>(game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
}
}
