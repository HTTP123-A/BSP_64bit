// xnetworka3b870m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka3b870m_types.h"

namespace game::xnetworka3b870m {
constexpr u32 kFunction_NetworkConsoleChannel_Construct = game::exe::fn::network::BSP_NetworkConsoleChannel_Construct;
constexpr u32 kFunction_NetworkConsoleChannel_DestroySlots = game::exe::fn::network::BSP_NetworkConsoleChannel_DestroySlots;
constexpr u32 kFunction_NetworkConsoleQueue820_Construct = game::exe::fn::network::BSP_NetworkConsoleQueue820_Construct;
constexpr u32 kFunction_NetworkConsoleQueue820_Destroy = game::exe::fn::network::BSP_NetworkConsoleQueue820_Destroy;
constexpr u32 kFunction_NetworkConsoleQueue82c_Construct = game::exe::fn::network::BSP_NetworkConsoleQueue82c_Construct;
constexpr u32 kFunction_NetworkConsoleQueue82c_Destroy = game::exe::fn::network::BSP_NetworkConsoleQueue82c_Destroy;
constexpr u32 kFunction_NetworkConsoleSend_ReceiveThreadEntry = game::exe::fn::network::BSP_NetworkConsoleSend_ReceiveThreadEntry;
constexpr u32 kFunction_NetworkConsoleSend_SendThreadEntry = game::exe::fn::network::BSP_NetworkConsoleSend_SendThreadEntry;
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_NetworkConsoleSend = game::exe::var::rdata::rdata_D23F48;   // table of functions
inline s32& g_CE2238 = global<s32>(game::exe::var::import::kernel32_CreateThread);
inline s32& g_CE22A0 = global<s32>(game::exe::var::import::kernel32_SetThreadPriority);
namespace exe {
inline s32 NetworkConsoleChannel_ReturnQueuesAndReset(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3B150, game::exe::fn::network::BSP_NetworkConsoleChannel_ReturnQueuesAndReset, self, {a1, a2}); }
inline s32 NetworkConsoleSendBase_Construct(Word self) { return callVia<s32>(k3_00A3CF00, game::exe::fn::network::BSP_NetworkConsoleSendBase_Construct, self); }
inline Object_9* CriticalSection_Create() { return callVia<Object_9*>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
}
}
