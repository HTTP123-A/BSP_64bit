// xnetworka3b870m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka3b870m_types.h"

namespace game::xnetworka3b870m {
constexpr u32 kFunction_NetworkConsoleChannel_Construct = 0xA3CE60;
constexpr u32 kFunction_NetworkConsoleChannel_DestroySlots = 0xA3A770;
constexpr u32 kFunction_NetworkConsoleQueue820_Construct = 0xA3A500;
constexpr u32 kFunction_NetworkConsoleQueue820_Destroy = 0xA3A520;
constexpr u32 kFunction_NetworkConsoleQueue82c_Construct = 0xA3A3D0;
constexpr u32 kFunction_NetworkConsoleQueue82c_Destroy = 0xA3A3E0;
constexpr u32 kFunction_NetworkConsoleSend_ReceiveThreadEntry = 0xA3CEE0;
constexpr u32 kFunction_NetworkConsoleSend_SendThreadEntry = 0xA3CEC0;
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_NetworkConsoleSend = 0xD23F48;   // table of functions
inline s32& g_CE2238 = global<s32>(0xCE2238);
inline s32& g_CE22A0 = global<s32>(0xCE22A0);
namespace exe {
inline s32 NetworkConsoleChannel_ReturnQueuesAndReset(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3B150, 0xA3B150, self, {a1, a2}); }
inline s32 NetworkConsoleSendBase_Construct(Word self) { return call<s32>(0xA3CF00, self); }
inline Object_9* CriticalSection_Create() { return callVia<Object_9*>(k3_00BD1860, 0xBD1860, 0); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
}
}
